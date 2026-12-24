// Unit:      unsorted/tFx_NatExplosion.cpp
// Functions: 0x004fed50 to 0x004fef80, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tFx_NatExplosion.h"
#include "unsorted/tApp3dBase.h"

void fn_004fed0a();	// 0x004fed0a, defined in unsorted/fn_004FE832.cpp

// FUNCTION: STARFLEETOP 0x004fed50
tFx_NatExplosion::tFx_NatExplosion()
{
	field_20.mSet( 0.0f, 0.0f, 0.0f );
	field_2c = 0.0f;
	fn_004fed0a();
}

// FUNCTION: STARFLEETOP 0x004fef80
void tFx_NatExplosion::vfunction2(void *a)
{
	tView3D *view = (tView3D *)a;	// HYPOTHESIS: the argument is the 3D view (the slots called are tView3D's)

	if (vfunction6() && (view->mGetCaps() & 0x20))
	{
		unsigned char blend = view->mEnableGlobalBlend(1);
		unsigned int shade = view->mSetShadeMode(3);
		unsigned int cull = view->mSetCullMode(0);
		fn_004fed98(view);
		view->mEnableGlobalBlend(blend);
		view->mSetCullMode(cull);
		view->mSetShadeMode(shade);
	}
}
