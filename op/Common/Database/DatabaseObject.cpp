#define XSTRING_OUT_OF_LINE_ASSIGN	// MATCH-ONLY: assign( string, pos, n ) of basic_string is called, never emitted here
#define XSTRING_OUT_OF_LINE_COPY_BUFFER	// MATCH-ONLY: _Copy of basic_string is called, never emitted here
#define EXCEPTION_OUT_OF_LINE_BASE_COPY	// MATCH-ONLY: the base copy constructor in the throw tables is 0x004283d4
#define DATASTORE_INLINE_NUMBER_WRITE	// MATCH-ONLY: StreamOut inlines the int32u write
#define DATASTORE_BUFFER_READ_LINE	// MATCH-ONLY: StreamIn's inlined read throws with the original's line
#include "unsorted/fn_0041a2f0_ostream.h"	// MATCH-ONLY: the stream classes' members are called, never emitted here
#include "Common/Database/DatabaseObject.h"
#include "Common/Exceptions/Validate.h"
#include "Common/OSVersion.h"
#include "Common/Thread/Optex.inl"
#include "Common/Log/LogStream.h"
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
namespace std { template<> ostream& operator<<( ostream& _O, const char* _X ); }	// MATCH-ONLY: called (0x00461164), never emitted here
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

namespace nDatabase
{

// The inlined basic_string::_Tidy of the name argument lacks the toolchain's _FROZEN test (the
// library difference noted at 0x00708820); the rest of 0x006fa540 lines up.
// FUNCTION: STARFLEETOP 0x006fa540
tDatabaseObject::tDatabaseObject( iObjectVersion versionNumber )
	: tStreamable( versionNumber )
	, fAccess( tThreadState::GetCurThreadState()->DefaultThreadObjectUse() )
	, fAlive( true )
	, fReferenceCount( 0 )
	, fLockEvent( new tThreadEvent( true, false, "", tThreadState::kUseThreadObject ) )
	, fLockID( 0 )
{
}

// FUNCTION: STARFLEETOP 0x006fa6d0
tDatabaseObject::tDatabaseObject( const tDatabaseObject& copy )
	: fAlive( true )
	, fReferenceCount( 0 )
	, fLockEvent( NULL )
{
	*this = copy;
}

// FUNCTION: STARFLEETOP 0x006fa870
tDatabaseObject& tDatabaseObject::operator=( const tDatabaseObject& other )
{
	tAllocatedClass::operator=( other );
	tStreamable::operator=( other );

	if( this != &other )
	{
		tOptex::tGuard guard( &fAccess );
		tOptex::tGuard otherGuard( &other.fAccess );

		delete fLockEvent;

		if( !other.fAlive )
		{
			nLog::error << "A dead database object was copyied" << nLog::report;
		}

		fID = other.fID;
		fLockEvent = NULL;
		fLockID = other.fLockID;
	}

	return *this;
}

// FUNCTION: STARFLEETOP 0x006fa9f0
bool tDatabaseObject::operator<( const tDatabaseObject& obj )
{
	return GetID() < obj.GetID() ? true : false;
}

// FUNCTION: STARFLEETOP 0x006faa20
bool tDatabaseObject::operator==( const tDatabaseObject& obj )
{
	return GetID() == obj.GetID() ? true : false;
}

}
// MATCH-ONLY: the expanded Enter stands on a class that adds nothing to tOptex; the others call the copy at 0x00429717.
class fn_006faa50_optex : public tOptex { public: void Enter(); };
#define GUARD_ENTER_OPTEX fn_006faa50_optex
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
#include "unsorted/fn_00429a18_guard.h"
inline void tOptex::Wait()
{
	::WaitForSingleObject( fEvent, INFINITE );
}

inline void fn_006faa50_optex::Enter()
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

namespace nDatabase
{

// FUNCTION: STARFLEETOP 0x006fa6b0
// FUNCTION: STARFLEETOP 0x006faa50
tDatabaseObject::~tDatabaseObject()
{
	fn_00429a18_guard guard( &fAccess );

	delete fLockEvent;

	if( fReferenceCount > 0 )
	{
		nLog::error << "A database object was deleted while it still had refrences" << nLog::report;
	}
}

// FUNCTION: STARFLEETOP 0x006fac20
void tDatabaseObject::MakeReadOnly()
{
	fn_00429a18_guard guard( &fAccess );

	fLockID = 0;
	if( fLockEvent != NULL )
	{
		delete fLockEvent;
		fLockEvent = NULL;
	}
}

// FUNCTION: STARFLEETOP 0x006fadc0
void tDatabaseObject::SetID( const tID& id )
{
	fID = id;
}

// FUNCTION: STARFLEETOP 0x006fade0
void tDatabaseObject::SetLockID( const int32u id )
{
	fn_00429a18_guard guard( &fAccess );

	fLockID = id;
}

// The inlined basic_string::_Tidy of the name argument lacks the toolchain's _FROZEN test (the
// library difference noted at 0x00708820); everything after it lines up 4 bytes later.
// FUNCTION: STARFLEETOP 0x006faf30
void tDatabaseObject::AttachToDB( const tID& id )
{
	tOptex::tGuard guard( &fAccess );

	if( fLockEvent == NULL )
		fLockEvent = new tThreadEvent( true, false, "", tThreadState::kUseThreadObject );

	fID = id;
	fLockID = 0;
}

// FUNCTION: STARFLEETOP 0x006fb0f0
void tDatabaseObject::RemoveFromDB()
{
	fn_00429a18_guard guard( &fAccess );

	fID = tID();
	fLockID = 0;
	if( fLockEvent != NULL )
		fLockEvent->Signal();
}

// FUNCTION: STARFLEETOP 0x006fb250
bool tDatabaseObject::Lock( int32u lockId )
{
	tOptex::tGuard guard( &fAccess );

// MATCH-ONLY: the validate below carries line 192 in the exe; the file's own numbering resumes after it.
#line 192
	validate( fLockEvent );
#line 301
	if( fLockID == 0 )
	{
		AddReference();
		fLockEvent->Reset();
		fLockID = lockId;
		return true;
	}
	else
	{
		return false;
	}
}

#line 213
// FUNCTION: STARFLEETOP 0x006fb3f0
void tDatabaseObject::UnLock()
{
	fn_00429a18_guard guard( &fAccess );

	validate( fLockEvent );
	fLockID = 0;
	fLockEvent->Signal();
	RemoveReference();
}

// FUNCTION: STARFLEETOP 0x006fb560
int32u tDatabaseObject::GetLockID() const
{
	fn_00429a18_guard guard( &fAccess );

	return fLockID;
}

// MATCH-ONLY: back to this file's own numbering; under the one above, this would share lines with MakeReadOnly.
#line 307
// FUNCTION: STARFLEETOP 0x006fb6a0
bool tDatabaseObject::IsLocked() const
{
	fn_00429a18_guard guard( &fAccess );

	if( fLockID == 0 )
		return false;

	return true;
}

// FUNCTION: STARFLEETOP 0x006fb7f0
void tDatabaseObject::Kill()
{
	fn_00429a18_guard guard( &fAccess );

	fAlive = false;
	guard.Leave();

	CheckForDeath();
}

// FUNCTION: STARFLEETOP 0x006fb900
bool tDatabaseObject::IsDead()
{
	fn_00429a18_guard guard( &fAccess );

	if( !fAlive )
		return true;

	return false;
}

// FUNCTION: STARFLEETOP 0x006fba50
void tDatabaseObject::AddReference()
{
	fn_00429a18_guard guard( &fAccess );

	fReferenceCount++;
}

// FUNCTION: STARFLEETOP 0x006fbb90
void tDatabaseObject::RemoveReference()
{
	fn_00429a18_guard guard( &fAccess );

// MATCH-ONLY: the validate below carries line 303 in the exe; this file's numbering above has drifted.
#line 303
	validate( fReferenceCount > 0 );
	if( fReferenceCount > 0 )
		fReferenceCount--;
	guard.Leave();

	CheckForDeath();
}

// FUNCTION: STARFLEETOP 0x006fbce0
void tDatabaseObject::CheckForDeath()
{
	fn_00429a18_guard guard( &fAccess );

	if( !fAlive && fReferenceCount == 0 )
	{
		guard.Leave();
		delete this;
	}
}

}

// The include sits here so the line records of the functions above stay as they are.
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/DataStore/DataStoreInput.h"

namespace nDatabase
{

// FUNCTION: STARFLEETOP 0x006fbe90
void tDatabaseObject::StreamOut( nDataStore::tOutput& output ) const
{
	output << fID << fLockID;
}

// FUNCTION: STARFLEETOP 0x006fc090
void tDatabaseObject::StreamIn( nDataStore::tInput& input )
{
	input >> fID >> fLockID;
}

}

// Claimed in unsorted/fn_0053F000.cpp (0x0053f34e).
template<> std::basic_ostream<char, std::char_traits<char> >& std::basic_ostream<char, std::char_traits<char> >::operator<<( unsigned long _X );

namespace nDatabase
{

// Opens the values of an insert statement with the object's ID; the derived classes write the rest.
// MATCH-ONLY: the linker folded tID::GetObjectID with tBaseException::GetFile (0x006fd600); the
// cast reaches it under the name the symbol table has.
// FUNCTION: STARFLEETOP 0x006fc140
void tDatabaseObject::SQLFillInsertStream( std::stringstream* SQL, bool lastOne )
{
	*SQL << "Values( " << (int32u)( (nException::tBaseException&)fID ).tBaseException::GetFile() << ", '1969-12-31 19:00:00', 0";
	if( lastOne )
		*SQL << " )";
	else
		*SQL << ", ";
}

}

// The compiler's adjustor thunk of the deleting destructor, for the base at +8.
// FUNCTION: STARFLEETOP 0x006fc450 ??_EtDatabaseObject@nDatabase@@W7AEPAXI@Z
