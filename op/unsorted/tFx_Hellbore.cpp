// Unit:      unsorted/tFx_Hellbore.cpp
// Functions: 0x004f6e89 to 0x004f6f1d, 5 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tFx_Hellbore.h"
#include "unsorted/tApp3dBase.h"

extern tMatrix gMatrix_0092f5b8;
extern int g_0092f60c;	// a texture id (the view's mPrimitiveTexID takes it)

// HYPOTHESIS: the two points are a place and a direction.
void fn_004f6fe9(const tMatrix &camera, tView3D *view, tPoint3 position, tPoint3 direction);

extern float g_009346b4;

// FUNCTION: STARFLEETOP 0x004f6e89
tFx_Hellbore::tFx_Hellbore()
{
	field_0e = 0;
	field_10 = g_009346b4;
}

// FUNCTION: STARFLEETOP 0x004f6ef6
// FUNCTION: STARFLEETOP 0x004f6f12
tFx_Hellbore::~tFx_Hellbore()
{
}

// FUNCTION: STARFLEETOP 0x004f6f1d
void tFx_Hellbore::vfunction2(void *a)
{
	tView3D *view = (tView3D *)a;	// HYPOTHESIS: the argument is the 3D view (the slots called are tView3D's)

	if (vfunction6() && field_3c)
	{
		view->mSetCameraMtx(gMatrix_0092f5b8);
		unsigned char blend = view->mEnableGlobalBlend(1);
		unsigned int shade = view->mSetShadeMode(5);
		unsigned int cull = view->mSetCullMode(0);
		view->mPrimitiveTexID(g_0092f60c);
		fn_004f6fe9(gMatrix_0092f5b8, view, field_20, field_2c);
		view->mEnableGlobalBlend(blend);
		view->mSetCullMode(cull);
		view->mSetShadeMode(shade);
		view->mSetCameraMtx(gMatrix_0092f5b8);
	}
}
