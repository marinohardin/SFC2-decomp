// Unit:      unsorted/tFx_HeavyDisruptor.cpp
// Functions: 0x004f4d5a to 0x004f5427, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tFx_HeavyDisruptor.h"
#include "unsorted/tApp3dBase.h"
#include "unsorted/fn_008cc620_object.h"

extern bool g_00934514;
extern long g_009344c8;

// FUNCTION: STARFLEETOP 0x004f4d5a
tFx_HeavyDisruptor::tFx_HeavyDisruptor()
{
	field_38 = 0.0f;
	if (!g_00934514)
	{
		g_009344c8 = g_008cc620->vfunction2("assets/textures/fx_Mauler_beam.bmp", 1, 0, 0);
		g_00934514 = 1;
	}
}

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
