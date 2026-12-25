// Unit:      Source/MetaClient/MetaClientShip/MetaClientShipPanel.cpp
// Functions: 0x005f2356 to 0x005f2c39, 8 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   game-release (harness/units.json)
#define tMetaClientShipPanel_field_e0_bytes
#include "unsorted/tMetaClientShipPanelCreator.h"
#include "unsorted/fn_004d2636_object.h"
#include "unsorted/fn_0060a54d_class.h"

void fn_004d3306( long arg1 );

// MATCH-ONLY: the SDK defines the guard's destructor inline; this unit needs its body to inline it.
inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// MATCH-ONLY: inline in the SDK; Optex.h declares it only. Its out-of-line copy (0x004297fa) is
// claimed in unsorted/tClientCharacter.cpp. The original sets no unwind state before the guard's
// release below, so the compiler knew Leave cannot throw; here that takes the throw().
inline void tOptex::Leave() throw()
{
	if( fUse != tThreadState::kIgnoreThreadObject )
	{
		if( fUseCriticalSections )
		{
			::LeaveCriticalSection( &fpSharedInfo->fCriticalSection );
		}
		else if( --fpSharedInfo->fRecurseCount > 0 )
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

// HYPOTHESIS: the object at +0x158, of which only a call through slot 5 of its vtable is seen.
class fn_005f2736_object
{
public:
	virtual void vfunction0();
	virtual void vfunction1();
	virtual void vfunction2();
	virtual void vfunction3();
	virtual void vfunction4();
	virtual void vfunction5();
};

// FUNCTION: STARFLEETOP 0x005f2736
void tMetaClientShipPanel::fn_005f2736()
{
	tOptex::tGuard guard( &field_b8 );

	reinterpret_cast< fn_005f2736_object* >( field_158 )->vfunction5();
	reinterpret_cast< fn_004d2636_object* >( field_e0 )->fn_004d290d();
	fn_004d3306( field_160 );
	fn_004d3306( field_164 );
	fn_00607d61()->fn_0060a672();
}

// FUNCTION: STARFLEETOP 0x005f2a58
void tMetaClientShipPanel::fn_005f2a58( long unused )
{
	tOptex::tGuard guard( &field_b8 );

	fn_005f294e();
}
