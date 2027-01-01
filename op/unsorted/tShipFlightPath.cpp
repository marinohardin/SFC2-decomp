// Unit:      unsorted/tShipFlightPath.cpp
// Functions: 0x00527c91 to 0x00528585, 6 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tEntityMgr.h"
#include "Tiger/tvectormath.h"
#include "unsorted/tApp3dBase.h"
#include "unsorted/tShipFlightPath.h"
#include "unsorted/fn_005288cb_Object.h"

// HYPOTHESIS: a double global at 0x00c7c148 holding the current time.
extern double g_00c7c148;
extern bool g_0096ea16;

// FUNCTION: STARFLEETOP 0x00527c91
void tShipFlightPath::vfunction2()
{
	if (g_00c7c148 == field_20)
	{
		return;
	}
	// MATCH-ONLY: the original reads the time again here instead of keeping the compared value.
	field_20 = *(volatile double*)&g_00c7c148;
	tObject_00423a6a_entity* entity = ((tEntityMgr*)&gObject_008e1060)->fn_004249d3(field_10);
	if (entity)
	{
		fn_00527ccd(entity);
		fn_00528032();
	}
}

// HYPOTHESIS: the object is a tShipFlightPath (it is drawn with that class's 0x00528698) and the
// argument is the view; the class and signature here are the ones the callers use.
// FUNCTION: STARFLEETOP 0x00528532
void fn_00528532_Object::fn_00528532(long a)
{
	if (g_0096ea16)
	{
		tView3D* view = (tView3D*)a;
		view->mPrimitiveTexID(0);
		view->mSetShadeMode(5);
		view->mSetCullMode(0);
		view->mBlendEnable(0);
		tShipFlightPath* path = (tShipFlightPath*)this;
		if (path->vfunction1(view))
		{
			path->fn_00528698(view);
		}
	}
}
