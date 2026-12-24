//	tSensorPanel.cpp: tSensorPanel.
// Evidence:  the exe's RTTI name for the class (original file unknown)

#include "unsorted/fn_004D3143.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tArea6Panel.h"
#include "unsorted/tObject_0040ce21.h"
#include "unsorted/tSensorGroupSystem.h"

extern tEntityMgr g_008e1060;
// The panel's name, a pointer to a string.
extern const char *g_0084d188;

// HYPOTHESIS: 0x00491c1f and 0x00491be7 override tArea6Panel's slots 4 and 6; they keep their
// address names.
class tSensorPanel : public tArea6Panel
{
public:
	tSensorPanel( tSensorGroupSystem *system );			// 0x00491b76
	virtual void fn_00491be7();
	void fn_00491c1f( int *p );
};

// FUNCTION: STARFLEETOP 0x00491b76
tSensorPanel::tSensorPanel( tSensorGroupSystem *system )
{
	field_08 = g_0084d188;
	field_04 = (tBaseWeapon *)system;
	static tObject_0040ce21 marker( "A6 sensor" );
	fn_00491be7();
}

// FUNCTION: STARFLEETOP 0x00491be7
void tSensorPanel::fn_00491be7()
{
	tObject_0042496f *pShip = (tObject_0042496f *)g_008e1060.mGetPlayersControledEntity();
	if ( pShip )
	{
		if ( !pShip->field_0xad4->vfunction96() )
		{
			fn_004d3340( "cSensorCloak" );
			fn_004d3340( "cCloakButton" );
		}
	}
}

// FUNCTION: STARFLEETOP 0x00491c1f
void tSensorPanel::fn_00491c1f( int *p )
{
	tSensorGroupSystem *system = (tSensorGroupSystem *)field_04;
	switch( *p )
	{
	case 0x100b6:
		system->fn_0043e642( fn_004d3551( (long)"A6_SENSOR", (long)"ECMRadio" ) - 1 );
		break;
	case 0x100b7:
		system->fn_0043e6ce( fn_004d3551( (long)"A6_SENSOR", (long)"ECCMRadio" ) - 1 );
		break;
	case 0x100b8:
	case 0x100b9:
	case 0x100ba:
	case 0x100bb:
	case 0x100bc:
	case 0x100bd:
		system->fn_0043e642( *p - 0x100b7 );
		break;
	case 0x100be:
	case 0x100bf:
	case 0x100c0:
	case 0x100c1:
	case 0x100c2:
	case 0x100c3:
		system->fn_0043e6ce( *p - 0x100bd );
		break;
	}
}
