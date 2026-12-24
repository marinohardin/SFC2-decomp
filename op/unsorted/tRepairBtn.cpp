// unsorted/tRepairBtn.cpp

#include "unsorted/fn_004D3143.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tEngineeringOfficerSystem.h"

// The class is in unsorted/tRepairBtn.h; empty lines keep the line numbers.
#include "unsorted/tRepairBtn.h"






// FUNCTION: STARFLEETOP 0x004d69e1
void tRepairBtn::vfunction48( int arg )
{
	tVarImageBtn::vfunction48( arg );
}

// HYPOTHESIS: the object at 0x008e1060 is the entity manager.
extern tEntityMgr g_008e1060;

// FUNCTION: STARFLEETOP 0x004d69ed
void tRepairBtn::vfunction43( tPoint pt )
{
	field_74.fn_0067f090( (tVisGroup *)this, 2, 0 );
	field_17c = true;
	tControl::vfunction18();
	vfunction42();
	if (field_180)
	{
		tEntityShip *ship = (tEntityShip *)g_008e1060.mGetPlayersControledEntity();
		if (ship)
		{
			tEngineeringOfficerSystem *engineer = ship->field_ad4->vfunction76();
			if (engineer)
				engineer->fn_0043b8c3( field_180 );
		}
	}
}
