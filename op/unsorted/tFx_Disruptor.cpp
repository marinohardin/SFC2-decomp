// Unit:      unsorted/tFx_Disruptor.cpp
// Functions: 0x004ee046 to 0x004ee864, 5 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tFx_Disruptor.h"
#include "unsorted/fn_008cc620_object.h"
#include "unsorted/tApp3dBase.h"

extern float g_0092f7cc;	// HYPOTHESIS: the type (copied to the base's float)
extern long g_0092f7c4;
extern bool g_0092f8d0;
extern tMatrix gMatrix_0092f5b8;

// FUNCTION: STARFLEETOP 0x004ee046
tFx_Disruptor::tFx_Disruptor()
{
	field_0e = 0;
	field_10 = g_0092f7cc;
	if (!g_0092f8d0)
	{
		g_0092f7c4 = g_008cc620->vfunction2( "assets/textures/disruptor-burst.bmp", 1, 0, 0 );
		g_0092f8d0 = 1;
	}
}

// FUNCTION: STARFLEETOP 0x004ee0aa
// FUNCTION: STARFLEETOP 0x004ee0c6
tFx_Disruptor::~tFx_Disruptor()
{
}

// FUNCTION: STARFLEETOP 0x004ee864
void tFx_Disruptor::vfunction2(void *a)
{
	tView3D *view = (tView3D *)a;	// HYPOTHESIS: the argument is the 3D view (the slots called are tView3D's)

	if (vfunction6() && field_3c)
	{
		view->mSetCameraMtx(gMatrix_0092f5b8);
		unsigned char blend = view->mEnableGlobalBlend(1);
		unsigned int shade = view->mSetShadeMode(5);
		unsigned int cull = view->mSetCullMode(0);
		view->mPrimitiveTexID(g_0092f7c4);
		fn_004ee0d1(gMatrix_0092f5b8, view, field_20, field_2c);
		view->mEnableGlobalBlend(blend);
		view->mSetCullMode(cull);
		view->mSetShadeMode(shade);
		view->mSetCameraMtx(gMatrix_0092f5b8);
	}
}

// FUNCTION: STARFLEETOP 0x004f6ea7
void tFx_Disruptor::vfunction12(const tPoint3 &p, const tPoint3 &p2, float a)
{
	vfunction5();
	field_20 = p;
	field_2c = p2;
	field_38 = a;
	field_14 = field_20;
}
