// Unit:      unsorted/tFx_HeavyDisruptor.cpp
// Functions: 0x004f4d5a to 0x004f5427, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tFx_HeavyDisruptor.h"
#include "unsorted/tApp3dBase.h"

// FUNCTION: STARFLEETOP 0x004f5427
void tFx_HeavyDisruptor::vfunction2(void *a)
{
	tView3D *view = (tView3D *)a;	// HYPOTHESIS: the argument is the 3D view (the slots called are tView3D's)

	if (vfunction6())
	{
		unsigned char blend = view->mEnableGlobalBlend(1);
		unsigned int shade = view->mSetShadeMode(3);
		unsigned int cull = view->mSetCullMode(0);
		fn_004f4db7(view);
		view->mEnableGlobalBlend(blend);
		view->mSetCullMode(cull);
		view->mSetShadeMode(shade);
	}
}
