//	tSensorPanel.cpp: tSensorPanel.
// Evidence:  the exe's RTTI name for the class (original file unknown)

#include "unsorted/fn_004D3143.h"
#include "unsorted/tEntityMgr.h"

extern tEntityMgr g_008e1060;

#include "unsorted/tSensorPanel.h"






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
