// Unit:      Switch/SwitchAddress.cpp
// Functions: 0x00717bf0 to 0x007183c0, 6 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   sdk-release (harness/units.json)

#define SWITCH_ADDRESS_MEMBERS	// MATCH-ONLY: the members of tAddress instead of padding

#include "Common/MemberCallback.h"
#include "Common/Exceptions/Validate.h"
#include "unsorted/nSwitch__tAddress.h"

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

inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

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
	tOptex::tGuard guard( &field_14 );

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
#line 105 "SwitchAddress.cpp"
		fNotifyCallbacks[notifyID] = callback;
	}

	if( param_2 )
	{
		fn_007176f0( callback );
	}

	return notifyID;
}

}
