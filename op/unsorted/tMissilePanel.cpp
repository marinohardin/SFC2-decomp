//	tMissilePanel.cpp: tMissilePanel.
// Evidence:  the exe's RTTI name for the class (original file unknown)

#include "unsorted/fn_004D3143.h"
#include "unsorted/tDroneRack.h"

#include "unsorted/tArea6Panel.h"
#include "unsorted/tPlayerShadow.h"
#include "unsorted/tObject_0040ce21.h"
#include "Tiger/tstringtag.h"

// Defined in unsorted/fn_004D3143.cpp; sets the value of the control with the given id.
long fn_004d33a8( long arg1, long arg2 );
long fn_004d338b( long arg1 );

// vtable 0x007a05e4: tArea6Panel's slots 4 and 6 overridden (slot 4 0x004908a3). The weapon
// at +4 is a drone rack here, whose long at +0x474 is the one read.
class tMissilePanel : public tArea6Panel
{
public:
	tMissilePanel( tDroneRack *rack );					// 0x004906f8
	virtual void vfunction5( int *p );					// slot 4, 0x004908a3
	virtual void vfunction7();							// slot 6
};

// The panel's name, a pointer to a string.
extern const char *g_0084d16c;
// HYPOTHESIS: the player object (tActualPlayer, through its base's slot 8).
extern tPlayerShadow *g_00917cdc;

// FUNCTION: STARFLEETOP 0x004906f8
tMissilePanel::tMissilePanel( tDroneRack *rack )
{
	field_08 = g_0084d16c;
	g_00917cdc->vfunction9( rack );
	field_04 = rack;
	char fireAll = rack->field_478;		// tDroneRack streams it as "fFireAllAtOnce"
	int fireMode = fireAll ? 0 : 1;
	fn_004d33a8( 0x1009e, fireMode );
	static tObject_0040ce21 marker( "A6 missiles" );

	tStringGroupTag *missileTag = new tStringGroupTag( "MissileType" );
	tStringGroupTag *rackTag = new tStringGroupTag( "RackType" );
	int rackType = rack->vfunction13() - 0x1f;		// HYPOTHESIS: the drone racks' system types start at 0x1f
	int missileType = rack->field_470 * 3 + rack->field_471;

	if( missileTag && missileType < missileTag->mGetNumElements() )
		fn_004d3179( "MissileType", missileTag->mGetString( missileType ) );
	if( rackTag && rackType < rackTag->mGetNumElements() )
		fn_004d3179( "RackType", rackTag->mGetString( rackType ) );

	if( missileTag )
		delete missileTag;
	if( rackTag )
		delete rackTag;
}


// FUNCTION: STARFLEETOP 0x0049086e
void tMissilePanel::vfunction7()
{
	switch ( static_cast<tDroneRack *>( field_04 )->field_474 )
	{
	case 1:
		fn_004d3340( "A6_Missilegauge2" );
	case 2:
		fn_004d3340( "A6_Missilegauge3" );
	case 3:
		fn_004d3340( "A6_Missilegauge4" );
	}
}

// FUNCTION: STARFLEETOP 0x004908a3
void tMissilePanel::vfunction5( int *p )
{
	if( *p != 0x1009e )
		return;
	long on = fn_004d338b( 0x1009e );
	tDroneRack *rack = static_cast<tDroneRack *>( field_04 );
	if( !on )
		rack->field_478 = 1;
	else
		rack->field_478 = 0;
	static tObject_0040ce21 marker( "A6 Drones Option" );
}
