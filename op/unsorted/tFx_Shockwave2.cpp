// Unit:      unsorted/tFx_Shockwave2.cpp
// Functions: 0x005067ee to 0x00506e94, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tFx_Shockwave2.h"
#include "unsorted/tApp3dBase.h"

void fn_0050678f();	// 0x0050678f, defined in unsorted/fn_00506000.cpp

// FUNCTION: STARFLEETOP 0x005067ee
tFx_Shockwave2::tFx_Shockwave2()
{
	field_20.mSet( 0.0f, 0.0f, 0.0f );
	field_2c = 0.0f;
	fn_0050678f();
}

// FUNCTION: STARFLEETOP 0x00506e94
void tFx_Shockwave2::vfunction2(void *a)
{
	tView3D *view = (tView3D *)a;	// HYPOTHESIS: the argument is the 3D view (the slots called are tView3D's)

	if (vfunction6() && (view->mGetCaps() & 0x20))
	{
		unsigned char blend = view->mEnableGlobalBlend(1);
		unsigned int shade = view->mSetShadeMode(3);
		unsigned int cull = view->mSetCullMode(0);
		fn_00506836(view);
		view->mEnableGlobalBlend(blend);
		view->mSetCullMode(cull);
		view->mSetShadeMode(shade);
	}
}
