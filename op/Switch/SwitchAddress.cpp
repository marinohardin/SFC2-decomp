// Unit:      Switch/SwitchAddress.cpp
// Functions: 0x00717bf0 to 0x007183c0, 6 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   sdk-release (harness/units.json)

#define SWITCH_ADDRESS_MEMBERS	// MATCH-ONLY: the members of tAddress instead of padding
#define DATASTORE_INLINE_NUMBER_WRITE	// MATCH-ONLY: StreamOut inlines the int32u writes
#define EXCEPTION_OUT_OF_LINE_BASE_COPY	// MATCH-ONLY: the base copy constructor in the throw tables is 0x004283d4
#define EXCEPTION_OUT_OF_LINE_BOUNDS_DTOR	// MATCH-ONLY: the destructor in the throw tables is 0x005b3315
#define DATASTORE_BUFFER_FILE "..\\Common\\DataStore\\DataStoreBuffer.cpp"	// MATCH-ONLY: the inlined reads throw with the original's file and line
#include "unsorted/fn_00428430_vector.h"	// MATCH-ONLY: StreamOut calls the game's range insert (0x00428430)
#include "Common/MemberCallback.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/Exceptions/Validate.h"
#include "unsorted/fn_00429a18_guard.h"
#include "unsorted/nSwitch__tAddress.h"
#include "Common/OSVersion.h"
// The original reports this file under its full source path; a #line directive cannot carry it
// (the compiler's listing step fails on a file it cannot open), so the macro names it itself.
#undef validate
#define validate( expr )											\
	if( !(expr) )													\
	{																\
		nException::tValidationFailed failed( #expr, "F:\\Projects\\Taldren\\Projects\\Switch\\SwitchAddress.cpp", __LINE__ );	\
		failed.ReportException();											\
	}

// HYPOTHESIS: the SDK defines these inline in its headers; the original inlines them here.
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

// MATCH-ONLY: StreamIn below expands the SDK's inline tOptex::Enter, while fn_00717bf0 and StreamOut
// call its out-of-line copy (0x00429717). With the body on tOptex itself the unit would emit a
// second copy of it, so it stands on a class that adds nothing to tOptex, with its own guard.
class fn_007181a0_optex : public tOptex
{
public:
	void Enter();
};

inline void fn_007181a0_optex::Enter()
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
			::WaitForSingleObject( fEvent, INFINITE );

			fpSharedInfo->fThreadId = threadId;
			fpSharedInfo->fRecurseCount = 1;
		}
	}
}

class fn_007181a0_guard
{
public:
	fn_007181a0_guard( tOptex* optex )
		: fOptex( optex )
	{
		Enter();
	}

	~fn_007181a0_guard()
	{
		if( fNeedToLeave )
		{
			fOptex->Leave();
		}
	}

	void Enter()
	{
		fNeedToLeave = true;
		static_cast< fn_007181a0_optex* >( fOptex )->Enter();
	}

protected:
	bool	fNeedToLeave;
	tOptex*	fOptex;
};

template< typename tnResult >
inline tCallback<tnResult>::~tCallback()
{}

template< typename tnMemberClass, typename tnResult >
inline tMemberCallback<tnMemberClass,tnResult>::tMemberCallback( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

namespace nSwitch
{

// FUNCTION: STARFLEETOP 0x00717bf0
int32 tAddress::fn_00717bf0( tCallback< tStatusChangeInfo >* callback, bool param_2 )
{
	fn_00429a18_guard guard( &field_14 );

	if( field_34 == NULL )
	{
		field_34 = new tMemberCallback< tAddress, long >( this, fn_007178f0 );
	}

	// Reuse a free place, or append.
	int32 notifyID;
	bool found = false;
	int32u i;
	for( i = 0; i < fNotifyCallbacks.size() && !found; ++i )
	{
		if( fNotifyCallbacks[i] == NULL )
		{
			found = true;
			notifyID = i;
		}
	}

	if( !found )
	{
		notifyID = i;
		// MATCH-ONLY: the cast names the folded insert (0x0071b780) by its one symbol.
		( (std::vector< int32u >&) fNotifyCallbacks ).push_back( (int32u&) callback );
	}
	else
	{
#line 240
		validate( notifyID < fNotifyCallbacks.size() );
#line 182 "SwitchAddress.cpp"
		fNotifyCallbacks[notifyID] = callback;
	}

	if( param_2 )
	{
		fn_007176f0( callback );
	}

	return notifyID;
}

// FUNCTION: STARFLEETOP 0x00717d90
void tAddress::fn_00717d90( int32 notifyID )
{
	fn_00429a18_guard guard( &field_14 );

#line 257
	validate( notifyID < fNotifyCallbacks.size() && fNotifyCallbacks[ notifyID ] );
#line 201 "SwitchAddress.cpp"

	fNotifyCallbacks[notifyID] = NULL;
}

const int32 kInvalidSwitch = -2;	// HYPOTHESIS: the name is the assertion's; its home is not recovered

// FUNCTION: STARFLEETOP 0x00717ec0
void tAddress::fn_00717ec0( int32 switchID )
{
	fn_007181a0_guard guard( &field_14 );

#line 268
	validate( switchID > kInvalidSwitch );
#line 215 "SwitchAddress.cpp"

	field_28 = switchID;
}

// MATCH-ONLY: 0x00718030 expands the SDK's inline tOptex::TryEnter as well, which 0x00717ec0 and
// StreamIn call; both bodies stand on a class of their own for the same reason as above.
class fn_00718030_optex : public tOptex
{
public:
	bool TryEnter();
	void Enter();
};

inline bool fn_00718030_optex::TryEnter()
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

inline void fn_00718030_optex::Enter()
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
			::WaitForSingleObject( fEvent, INFINITE );

			fpSharedInfo->fThreadId = threadId;
			fpSharedInfo->fRecurseCount = 1;
		}
	}
}

class fn_00718030_guard
{
public:
	fn_00718030_guard( tOptex* optex )
		: fOptex( optex )
	{
		Enter();
	}

	~fn_00718030_guard()
	{
		if( fNeedToLeave )
		{
			fOptex->Leave();
		}
	}

	void Enter()
	{
		fNeedToLeave = true;
		static_cast< fn_00718030_optex* >( fOptex )->Enter();
	}

protected:
	bool	fNeedToLeave;
	tOptex*	fOptex;
};

// FUNCTION: STARFLEETOP 0x00718030
bool tAddress::fn_00718030( const tAddress& other ) const
{
	fn_00718030_guard guard( &field_14 );

	return field_28 == other.field_28 && field_2c == other.field_2c;
}

// FUNCTION: STARFLEETOP 0x007181a0
void tAddress::StreamIn( nDataStore::tInput& input )
{
	fn_007181a0_guard guard( &field_14 );

	if( fTempAddress )
	{
		fn_00717580( false );
	}

	input >> field_28 >> field_2c;
}

// FUNCTION: STARFLEETOP 0x007183c0
void tAddress::StreamOut( nDataStore::tOutput& output ) const
{
	fn_00429a18_guard guard( &field_14 );

#line 330
	validate( fTempAddress == false );
#line 366 "SwitchAddress.cpp"

	output << field_28;
	output << field_2c;
}

}
