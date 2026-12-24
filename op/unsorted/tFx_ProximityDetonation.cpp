//	tFx_ProximityDetonation.cpp: tFx_ProximityDetonation, the effect of a proximity detonation.
// Unit:      unsorted/tFx_ProximityDetonation.cpp
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)

#include "unsorted/tFx_ProximityDetonation.h"
#include "unsorted/tApp3dBase.h"

// FUNCTION: STARFLEETOP 0x005044da
tFx_ProximityDetonation::tFx_ProximityDetonation()
{
	field_20.mSet(0.0f, 0.0f, 0.0f);
	field_2c = 0.0f;
}

// FUNCTION: STARFLEETOP 0x00504af2
void tFx_ProximityDetonation::vfunction2(void *a)
{
	tView3D *view = (tView3D *)a;	// HYPOTHESIS: the argument is the 3D view (the slots called are tView3D's)

	if (vfunction6() && (view->mGetCaps() & 0x20))
	{
		unsigned char blend = view->mEnableGlobalBlend(1);
		unsigned int shade = view->mSetShadeMode(3);
		unsigned int cull = view->mSetCullMode(0);
		fn_00504500(view);
		view->mEnableGlobalBlend(blend);
		view->mSetCullMode(cull);
		view->mSetShadeMode(shade);
	}
}
