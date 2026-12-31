// Unit:      unsorted/fn_005F1CDF.cpp
// Functions: 0x005f1cdf to 0x005f1d27, 3 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Thread/Optex.h"
#include "Common/Thread/ThreadState.h"
#include "Tiger/tvectormath.h"
#include "unsorted/g_00c39730_Owner.h"

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: fn_005d4c97 returns the current thread's state; name not known.
tThreadState* fn_005d4c97();

// MATCH-ONLY: the manifest tool reads a global only without a parameter list, so the constructor's
// argument is spelled by a macro.
#define FN_005F1CDF_USE fn_005d4c97()->DefaultThreadObjectUse()

// HYPOTHESIS: the atexit registration of a global whose destructor is the one folded at
// 0x004bd431; the global is not identified.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005f1cb2
void fn_005f1cb2()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: a global matrix at 0x00c39748; its name is not known.
// FUNCTION: STARFLEETOP 0x005f1cc3
tMatrix g_00c39748;

// FUNCTION: STARFLEETOP 0x005f1d0c
// FUNCTION: STARFLEETOP 0x005f1d00
// FUNCTION: STARFLEETOP 0x005f1cdf
tOptex g_00c39730_Owner::g_00c39730 = FN_005F1CDF_USE;

#define tMetaClientShipPanel_constructor
#include "Common/MemberCallback.h"
#include "Common/Settings.h"
#include "Common/Timer/HeartbeatTimer.h"
#include "Common/Timer/WinTimer.h"
#include "unsorted/fn_005d2a41_Object.h"
#include "unsorted/tAddressMgr.h"
#include "unsorted/tMetaClientShipPanelCreator.h"
#include "unsorted/tObject_005d27f1.h"

// HYPOTHESIS: fn_005d481f returns the server settings; name not known.
tSettings* fn_005d481f();

// The callback constructor is inlined in the constructor below.
template< typename tnMemberClass, typename tnResult >
inline tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

// HYPOTHESIS: the casts: the object 0x005d27f1 returns is tAddressMgr, one of whose getters
// (0x005d2cad) is claimed on fn_005d2a41_Object; and the timer's callback takes an int32u, which
// 0x005f2a58 is claimed with as a long.
// FUNCTION: STARFLEETOP 0x005f1d27
tMetaClientShipPanel::tMetaClientShipPanel() :
	fEconomyRelayID( ( (fn_005d2a41_Object*)fn_005d27f1() )->fn_005d2cad() ),
	field_dc( ( (tAddressMgr*)fn_005d27f1() )->GetCharacterRelayAddress() ),
	fBidListBox_Class( 0 ),
	fBidListBox_BPV( 0 ),
	fBidListBox_CurBid( 0 ),
	fBidListBox_YourBid( 0 ),
	fBidListBox_Closing( 0 ),
	field_15c( 0 ),
	field_17c( new fn_00556ab0_Member )
{
	// The block of its own lets the number share its stack slot with the initializer's new object.
	{
		long singleThreaded = 0;
		fn_005d481f()->GetValue( "ServerSetup/Settings/SingleThreaded", &singleThreaded );
		if( singleThreaded == 0 )
		{
			field_158 = (tObject*)new tWinTimer;
		}
		else
		{
			field_158 = (tObject*)new tHeartbeatTimer;
		}
	}
	field_15c = (tObject*)new tMemberCallback< tMetaClientShipPanel, int32u >( this, (void (tMetaClientShipPanel::*)( int32u ))&tMetaClientShipPanel::fn_005f2a58 );
	field_1c8 = 0;
}
