//	tFx_TRBeam.cpp: tFx_TRBeam, a beam's effect.
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)

#include "unsorted/tFx_TRBeam.h"
#include "unsorted/tApp3dBase.h"

// FUNCTION: STARFLEETOP 0x0050878d
void tFx_TRBeam::vfunction2(void *a)
{
	tView3D *view = (tView3D *)a;	// HYPOTHESIS: the argument is the 3D view (the slots called are tView3D's)

	if (vfunction6())
	{
		unsigned char blend = view->mEnableGlobalBlend(1);
		unsigned int shade = view->mSetShadeMode(3);
		unsigned int cull = view->mSetCullMode(0);
		fn_0050816e(view);
		view->mEnableGlobalBlend(blend);
		view->mSetCullMode(cull);
		view->mSetShadeMode(shade);
	}
}
