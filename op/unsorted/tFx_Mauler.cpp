// Unit:      unsorted/tFx_Mauler.cpp
// Functions: 0x004fcc33 to 0x004fd2d0, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tFx_Mauler.h"
#include "unsorted/tApp3dBase.h"
#include "unsorted/fn_008cc620_object.h"

extern char g_00946294;
extern long g_00946248;	// HYPOTHESIS: the beam's texture handle

// FUNCTION: STARFLEETOP 0x004fcc33
tFx_Mauler::tFx_Mauler()
{
	field_38 = 0.0f;
	if (!g_00946294)
	{
		g_00946248 = g_008cc620->vfunction2("assets/textures/fx_mauler_beam.bmp", 1, 0, 0);
		g_00946294 = 1;
	}
}

// FUNCTION: STARFLEETOP 0x004fd2d0
void tFx_Mauler::vfunction2(void *a)
{
	tView3D *view = (tView3D *)a;	// HYPOTHESIS: the argument is the 3D view (the slots called are tView3D's)

	if (vfunction6())
	{
		unsigned char blend = view->mEnableGlobalBlend(1);
		unsigned int shade = view->mSetShadeMode(3);
		unsigned int cull = view->mSetCullMode(0);
		fn_004fcc90(view);
		view->mEnableGlobalBlend(blend);
		view->mSetCullMode(cull);
		view->mSetShadeMode(shade);
	}
}
