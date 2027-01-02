// Common/Log/LogStream.cpp
#define XSTRING_OUT_OF_LINE_COPY_BUFFER	// MATCH-ONLY: _Copy of basic_string is called, never emitted here
#define OPTEX_OWNER_TEST	// MATCH-ONLY: declares tOptex::CurThreadOwnsOptex

#define FN_00402E5D_STREAMBUF_INLINE_CONSTRUCTOR	// MATCH-ONLY: 0x006fe4f0 expands it
#define FN_00402E5D_STREAMBUF_INLINE_DESTRUCTOR	// MATCH-ONLY: 0x006fe620 expands it
#include "unsorted/fn_00402e5d_streambuf.h"	// MATCH-ONLY: the stream buffer's members are called, never emitted here
#include <ostream>
namespace std { template<> ostream& operator<<( ostream& _O, const char* _X ); }	// MATCH-ONLY: called (0x00461164), never emitted here
#include "Common/BaseTypes.h"
#include "Common/OSVersion.h"
#include "Common/Thread/ThreadState.h"

#include "Common/Log/LogStream.h"

// HYPOTHESIS: the SDK defines this destructor inline in its header; the original inlines it
// into ~tStreamBuf.
inline tOptex::~tOptex()
{
	if( fUse != tThreadState::kIgnoreThreadObject )
	{
		if( fUseCriticalSections && fpSharedInfo != NULL )
		{
			::DeleteCriticalSection( &fpSharedInfo->fCriticalSection );
		}

		if( fEvent != NULL )
		{
			::CloseHandle( fEvent );
		}

		if( fFileMapping == NULL )
		{
			delete fpSharedInfo;
		}
		else
		{
			::UnmapViewOfFile( fpSharedInfo );
			::CloseHandle( fFileMapping );
		}
	}
}

namespace nLog
{

// MATCH-ONLY: the destructor itself is 0x006fe360; this is the compiler's deleting form.
// FUNCTION: STARFLEETOP 0x006feed0
tLogStream::~tLogStream()
{}

// FUNCTION: STARFLEETOP 0x006fe4f0
tLogStream::tStreamBuf::tStreamBuf( tLog* eventLog )
	: fLog( eventLog )
	, fEventType( tLog::kErrorEvent )
	, fLockType( false )
	, fAccess( tThreadState::GetCurThreadState()->DefaultThreadObjectUse() )
{}

// FUNCTION: STARFLEETOP 0x006fe600
// FUNCTION: STARFLEETOP 0x006fe620
tLogStream::tStreamBuf::~tStreamBuf()
{}

// FUNCTION: STARFLEETOP 0x006fe720
std::streamsize tLogStream::tStreamBuf::xsputn( const char* text, std::streamsize n )
{
	LockAccess();

	if( n == 0 )
		return 0;

	if( text[0] == '%' && text[n - 1] == '%' )
	{
		fCommand.assign( text, n );
		RunCommand();
	}
	else
	{
		fEventBuffer.append( text, n );
	}

	return n;
}

// FUNCTION: STARFLEETOP 0x006fe880
int tLogStream::tStreamBuf::overflow( int ch )
{
	LockAccess();
	return xsputn( (const char*)&ch, 1 );
}

// The original shares this return-0 body between unrelated classes.
// FUNCTION: STARFLEETOP 0x006fe8a0
int tLogStream::tStreamBuf::underflow()
{
	return 0;
}

// FUNCTION: STARFLEETOP 0x006fe8b0
void tLogStream::tStreamBuf::Report()
{
	LockAccess( true );
	fLog->LogReport( fEventType, fEventBuffer.c_str(), 0, 0x400f0001, NULL );
	fEventBuffer.erase();
	LockAccess( false );
}

}

// HYPOTHESIS: the SDK defines these members inline; LockAccess below expands all of them. The
// owner test's name is from the assertion string of nDatabase::tDatabase::Lock (0x00704a10).
inline bool tOptex::CurThreadOwnsOptex()
{
	if( fUse == tThreadState::kIgnoreThreadObject )
	{
		return false;
	}

	if( fpSharedInfo->fThreadId == ::GetCurrentThreadId() )
	{
		return true;
	}

	return false;
}

inline bool tOptex::TryEnter()
{
	if( fUse == tThreadState::kIgnoreThreadObject )
	{
		return false;
	}

	if( fUseCriticalSections )
	{
		return false;
	}

	int32u threadId = ::GetCurrentThreadId();

	bool thisThreadOwnsTheOptex = false;
	int32u spinCount = fpSharedInfo->fSpinCount;

	do
	{
		thisThreadOwnsTheOptex = ( 0 == ( *( OSSPECIFIC::OS_InterlockedCompareExchange ) )( &fpSharedInfo->fLockCount, 1, 0 ) );

		if( thisThreadOwnsTheOptex )
		{
			fpSharedInfo->fThreadId = threadId;
			fpSharedInfo->fRecurseCount = 1;
		}
		else
		{
			if( fpSharedInfo->fThreadId == threadId )
			{
				::InterlockedIncrement( &fpSharedInfo->fLockCount );
				fpSharedInfo->fRecurseCount++;
				thisThreadOwnsTheOptex = TRUE;
			}
		}
	} while( !thisThreadOwnsTheOptex && ( spinCount-- > 0 ) );

	return( thisThreadOwnsTheOptex );
}

inline void tOptex::Wait()
{
	::WaitForSingleObject( fEvent, INFINITE );
}

inline void tOptex::Enter()
{
	if( fUse == tThreadState::kIgnoreThreadObject )
	{
		return;
	}

	if( fUseCriticalSections )
	{
		::EnterCriticalSection( &( fpSharedInfo->fCriticalSection ) );
		return;
	}

	if( TryEnter() )
	{
		return;
	}

	int32u threadId = ::GetCurrentThreadId();

	if( ::InterlockedIncrement( &fpSharedInfo->fLockCount ) == 1 )
	{
		fpSharedInfo->fThreadId = threadId;
		fpSharedInfo->fRecurseCount = 1;
	}
	else
	{
		if( fpSharedInfo->fThreadId == threadId )
		{
			fpSharedInfo->fRecurseCount++;
		}
		else
		{
			Wait();

			fpSharedInfo->fThreadId = threadId;
			fpSharedInfo->fRecurseCount = 1;
		}
	}
}

inline void tOptex::Leave()
{
	if( fUse != tThreadState::kIgnoreThreadObject )
	{
		if( fUseCriticalSections )
		{
			::LeaveCriticalSection( &fpSharedInfo->fCriticalSection );
		}
		else
		{
			--fpSharedInfo->fRecurseCount;
			if( fpSharedInfo->fRecurseCount > 0 )
			{
				::InterlockedDecrement( &fpSharedInfo->fLockCount );
			}
			else
			{
				fpSharedInfo->fThreadId = 0;
				if( ::InterlockedDecrement( &fpSharedInfo->fLockCount ) > 0 )
				{
					::SetEvent( fEvent );
				}
			}
		}
	}
}

namespace nLog
{

// FUNCTION: STARFLEETOP 0x006fea30
void tLogStream::tStreamBuf::LockAccess( bool lock )
{
	if( lock )
	{
		if( !fAccess.CurThreadOwnsOptex() )
		{
			fAccess.Enter();
		}
	}
	else
	{
		fAccess.Leave();
	}
}

// FUNCTION: STARFLEETOP 0x006febb0
void tLogStream::tStreamBuf::RunCommand()
{
	if( fCommand == "%%" )
	{
		Report();
	}
	else if( !fLockType )
	{
		if( fCommand == "%warning%" )
			fEventType = tLog::kWarningEvent;
		else if( fCommand == "%error%" )
			fEventType = tLog::kErrorEvent;
		else if( fCommand == "%info%" )
			fEventType = tLog::kInformationEvent;
		else if( fCommand == "%audit_success%" )
			fEventType = tLog::kAuditSuccess;
		else if( fCommand == "%audit_fail%" )
			fEventType = tLog::kAuditFailure;
	}
}

// FUNCTION: STARFLEETOP 0x006feda0
void tLogStream::tStreamBuf::SetEventType( tLog::tEventType eventType )
{
	fEventType = eventType;
	if ( eventType != 0 )
		fLockType = true;
	else
		fLockType = false;
}

// FUNCTION: STARFLEETOP 0x006fedc0
tLogStream::tLogStream( tLog::tEventType eventType )
	: std::basic_ostream< char, std::char_traits< char > >( 0 )
	, fStreamBuf( tLog::Instance() )
{
	fStreamBuf.SetEventType( eventType );
	init( &fStreamBuf );
}

// FUNCTION: STARFLEETOP 0x006fef00
std::ostream& __cdecl report( std::ostream& stream )
{
	return stream << "%%";
}

};

extern "C" int atexit( void ( __cdecl * )() );
void fn_004bd431();

// HYPOTHESIS: registers the empty destructor at 0x004bd431 for a global not identified.
// FUNCTION: STARFLEETOP 0x006fef40
void fn_006fef40()
{
	atexit( fn_004bd431 );
}
