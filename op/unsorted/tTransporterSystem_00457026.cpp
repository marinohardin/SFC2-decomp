// Unit:      unsorted/tTransporterSystem_00457026.cpp
// Functions: 0x00457026 to 0x0045721e, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tNetMsg_kLayMine.h"
#include "unsorted/tTransporterSystem.h"
#include "unsorted/tWeaponsOfficerSystem.h"
#include "unsorted/tShieldGroup.h"
#include "unsorted/tShieldSystem.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tAIHelmOfficer.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tScrollText_Base.h"
#include "unsorted/tObject_0040ce21.h"
#include "unsorted/fn_0040a5f5_Object.h"

extern tEntityMgr g_008e1060;
extern tScrollText_Base* g_0096908c;
// HYPOTHESIS: data the scrolling text takes by address as its third argument; its type is not
// known, and tScrollText_Base declares that argument as a long.
extern const char g_0079e440[];

int fn_00454339( short );

// HYPOTHESIS: beams a mine to a point: takes one off the weapons officer's supply, acts on the
// shield facing the point, starts the recharge and tells every machine to lay the mine.
// FUNCTION: STARFLEETOP 0x00457026
void tTransporterSystem::fn_00457026( struct tPoint3 aPoint )
{
	tNetMsg_kLayMine msg;
	tEntityShip *ship = (tEntityShip *)vfunction33();
	if( ship && !ship->vfunction32() && field_90 && dc_HasReadyTransporter() )
	{
		int bits = fn_00454339( g_008e1060.mDirectionToPoint( ship, aPoint ) );
		int facing = 0;
		for( ; bits; bits >>= 1 )
			facing++;
		facing--;

		tShieldGroup *shields = (tShieldGroup *)ship->field_ad4->vfunction93();
		tShieldSystem *shield = 0;
		if( shields )
			shield = shields->fn_00441226( facing );

		tWeaponsOfficerSystem *weapons = ship->field_ad4->vfunction78();
		tValue<long> &supply = weapons->field_d8;
		supply.vfunction2( supply.m18 - 1 );
		if( supply.m18 < 0 )
		{
			supply.vfunction2( 0 );
			return;
		}
		if( shield && ship->fn_004156b8( facing ) )
			shield->vfunction105();
		((fn_0040a5f5_Object *)weapons)->fn_0040a5f5( supply.m18 );

		int charge = vfunction11() * 2;
		field_90 = false;
		field_8c = 0.5f / charge;
		static tObject_0040ce21 marker( "beam Bthhhht!" );
		msg.field_4 = aPoint;
		msg.field_14 = 1;
		msg.field_10 = g_008e1060.mGetNextPlayerID();
		msg.field_15 = 1;
		gNetControl.mQueueMsg( &msg, 0x17, vfunction37(), 0.0 );
		fn_0045621a( 1 );
		if( ship->vfunction59() >= 0 )
		{
			ship->vfunction61();
			tID id = ship->fID;
			if( ((tObject_00525081 *)&g_008e1060)->fn_00525081() == id )
				g_0096908c->vfunction5( "WeaselWarning", 4, (long)g_0079e440, 0.25f );
		}
	}
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x0045721d _$E16

// The library's vector::erase( iterator ) for the transporter's hold items.
// MATCH-ONLY: written as a specialization so the body sits in this unit.
// FUNCTION: STARFLEETOP 0x0045721e
template<>
std::vector< tTransporterHoldItem >::iterator std::vector< tTransporterHoldItem >::erase( iterator _P )
{
	std::copy( _P + 1, end(), _P );
	_Destroy( _Last - 1, _Last );
	--_Last;
	return _P;
}

// MATCH-ONLY: never called; makes VC6 emit the specialization above.
void fn_0045721e_use( std::vector< tTransporterHoldItem >& v )
{
	v.erase( v.begin() );
}
