//	tFx_Shockwave.cpp: tFx_Shockwave, a shockwave's effect.
// Unit:      unsorted/tFx_Shockwave.cpp
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)

#include "unsorted/tFx_Shockwave.h"
#include "unsorted/tApp3dBase.h"

// FUNCTION: STARFLEETOP 0x0050555a
tFx_Shockwave::tFx_Shockwave()
{
	field_20.mSet(0.0f, 0.0f, 0.0f);
	field_2c = 0.0f;
}

// FUNCTION: STARFLEETOP 0x00505c97
void tFx_Shockwave::vfunction2(void *a)
{
	tView3D *view = (tView3D *)a;	// HYPOTHESIS: the argument is the 3D view (the slots called are tView3D's)

	if (vfunction6() && (view->mGetCaps() & 0x20))
	{
		unsigned char blend = view->mEnableGlobalBlend(1);
		unsigned int shade = view->mSetShadeMode(3);
		unsigned int cull = view->mSetCullMode(0);
		fn_00505580(view);
		view->mEnableGlobalBlend(blend);
		view->mSetCullMode(cull);
		view->mSetShadeMode(shade);
	}
}
