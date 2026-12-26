// Unit:      unsorted/nSwitch__tInterSwitchConnection.cpp

#define SWITCH_CONNECTION_MEMBERS	// MATCH-ONLY: the members of tInterSwitchConnection instead of padding

#include "Common/DataStore/DataStoreBuffer.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/Exceptions/Validate.h"
#include "Switch/SwitchDirectory.h"

// Defined in unsorted/fn_0053B000.cpp.
template<> void std::vector< unsigned char >::reserve( size_type _N );

// MATCH-ONLY: the SDK's inline members of the buffer and its writer, which their headers only
// declare; the constructor 0x0071d960 expands them.
inline nDataStore::tBuffer::tBuffer( iBufferSize initSize )
{
	fBuffer.reserve( initSize );
}

inline nDataStore::tBuffer::~tBuffer()
{
}

// MATCH-ONLY: one more inline level around the buffer's allocation, for 0x0071d960: the original
// expands the constructor of its two tBuffer members and calls the one of the writer's buffer
// (0x0053b216), and the compiler makes that choice by how deep the call is nested.
// HYPOTHESIS: where the original has the extra level is not recovered.
inline nDataStore::tBuffer* fn_0071d960_newBuffer( int32u initSize )
{
	return new nDataStore::tBuffer( initSize );
}

inline nDataStore::tOutput::tOutput( int32u initSize )
	: fOutputFlags( fDefaultOutputFlags ), fCleanUpBuffer( true )
{
	fBuffer = fn_0071d960_newBuffer( initSize );
	if( !fBuffer )
	{
		nException::tValidationFailed failed( "fBuffer", "..\\Common\\DataStore\\DataStoreOutput.cpp", 33 );
		failed.ReportException();
	}
}

inline nDataStore::tBuffer* nDataStore::tOutput::Close( bool cleanUpBuffer )
{
	tBuffer* result = 0;
	if( fBuffer )
	{
		if( cleanUpBuffer )
			delete fBuffer;
		else
			result = fBuffer;
		fBuffer = 0;
	}
	return result;
}

inline nDataStore::tOutput::~tOutput()
{
	Close( fCleanUpBuffer );
}

inline const nDataStore::tBuffer* nDataStore::tOutput::GetBuffer() const
{
	return fBuffer;
}

// MATCH-ONLY: the SDK's smart pointer default constructors, which SmartPtr.h only declares.
template< typename tnPtr >
inline tConstSmartPtr<tnPtr>::tConstSmartPtr() :
	fObject( NULL )
{
}

template< typename tnPtr >
inline tSmartPtr<tnPtr>::tSmartPtr()
{
}

// MATCH-ONLY: the SDK's smart pointer assignment, which SmartPtr.h only declares; the original
// inlines it.
inline tSmartPtr<nSwitch::tSwitchDirectory>& tSmartPtr<nSwitch::tSwitchDirectory>::operator=( const tSmartPtr<nSwitch::tSwitchDirectory>& copy )
{
	nSwitch::tSwitchDirectory* pPtr = copy.fObject;
	if( fObject != pPtr )
	{
		if( fObject )
		{
			fObject->Release();
		}
		if( pPtr )
		{
			fObject = pPtr;
			pPtr->AddRef();
		}
		else
		{
			fObject = 0;
		}
	}
	return *this;
}

// The SDK's inline members of tOptex and its guard, as in unsorted/fn_0071B690.cpp; Optex.h only
// declares them. The destructor 0x0071db50 expands ~tOptex; Enter, Leave and the _Destroy of the
// buffers' vectors stay calls there because the compiler stops expanding, which needs the bodies of
// Enter, TryEnter and Leave in view.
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

namespace OSSPECIFIC
{
	extern LONG (*OS_InterlockedCompareExchange)( LPLONG Destination, LONG Exchange, LONG Comperand );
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

inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// FUNCTION: STARFLEETOP 0x0071d960
nSwitch::tInterSwitchConnection::tInterSwitchConnection() :
	field_0c( -2 ),
	field_2c( 4 )
{
	nDataStore::tOutput output;
	output << field_30;
	field_24 = (int8u)output.GetBuffer()->Size();
	fn_0071e2d0();
}

// HYPOTHESIS: every byte agrees; the differences are the names of two callees. 0x00702d80 is claimed
// as ~tRefCount (unsorted/tRefCount.cpp), which the library matches name as another class's
// destructor. 0x006dfe40 is the empty _Destroy that the vectors of plain values share; the buffers
// call it for unsigned char, and the symbol table names it for other element types only.
// FUNCTION: STARFLEETOP 0x0071db50
nSwitch::tInterSwitchConnection::~tInterSwitchConnection()
{
	// Taking both locks waits for any thread that still holds one of them.
	tOptex::tGuard guard( &field_a4 );
	tOptex::tGuard guard2( &field_10 );
}

// FUNCTION: STARFLEETOP 0x0071dd50
void nSwitch::tInterSwitchConnection::vfunction2( tSmartPtr< tSwitchDirectory > directory, long switchID )
{
	field_08 = directory;
	field_0c = switchID;
}
