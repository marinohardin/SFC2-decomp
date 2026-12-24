// Unit:      unsorted/fn_004AE000.cpp
// Functions: 0x004ae497 to 0x004ae497, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tState_Tactical.h"
#include "unsorted/tObject_00918888.h"
#include "Source/entity/entity_physical.h"

using namespace tState_Namespace_Tactical;

extern tCameraMgrEx g_00918890;

// HYPOTHESIS: gives the point the camera looks at and the radius around it: those of the target
// when the camera manager's slot 10 says so and there is one, else those of the followed ship.
// It never reads ecx and pops its two arguments, so it is written as a free __stdcall function;
// it may be a member of a camera.
// FUNCTION: STARFLEETOP 0x004ae497
void __stdcall fn_004ae497( tPoint3 *point, float *radius )
{
	// HYPOTHESIS: both are physical entities (0x004130d0 is called on them).
	tPhysicalEntity *ship = (tPhysicalEntity *) g_00918890.field_1d8;
	if( ship )
	{
		// MATCH-ONLY: the test and the first call read the manager's member, the rest the local.
		tPhysicalEntity *target;
		if( ( (tCameraMgr *) gObject_00918888 )->vfunction11() && ( target = (tPhysicalEntity *) g_00918890.field_1dc, g_00918890.field_1dc ) )
		{
			tPoint3 offset = ( (tPhysicalEntity *) g_00918890.field_1dc )->fn_004130d0();
			*point = target->fCurrPos + offset;
			( (tCameraMgr *) gObject_00918888 )->vfunction17( offset.z );
			*radius = target->vfunction14();
		}
		else
		{
			tPoint3 offset = ship->fn_004130d0();
			*point = ship->fCurrPos + offset;
			( (tCameraMgr *) gObject_00918888 )->vfunction17( offset.z );
			*radius = ship->vfunction14();
		}
	}
	else
	{
		point->x = 0.0f;
		point->y = 0.0f;
		point->z = 0.0f;
		*radius = 132.0f;
	}
}
