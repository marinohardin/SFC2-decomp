//	tFx_ESGLance.cpp: tFx_ESGLance, the effect of an ESG lance.
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)

#include "unsorted/tFx_ESGLance.h"
#include "unsorted/fn_008cc620_object.h"
#include "unsorted/tApp3dBase.h"

extern long g_00934068;
extern bool g_009340d8;

// FUNCTION: STARFLEETOP 0x004f242a
tFx_ESGLance::tFx_ESGLance()
{
	field_38 = 0.0f;
	field_3c = 0;
	if (!g_009340d8)
	{
		g_00934068 = g_008cc620->vfunction2( "assets/textures/lance3.bmp", 1, 0, 0 );
		g_009340d8 = 1;
	}
}

// FUNCTION: STARFLEETOP 0x004f24df
float tFx_ESGLance::fn_004f24df(float a)
{
	if (field_38 >= 0.165)
	{
		return a;
	}
	float t = field_38 * 6.0606060606060606;
	return t * t * t * a;
}

// FUNCTION: STARFLEETOP 0x004f28e3
void tFx_ESGLance::vfunction2(void *a)
{
	tView3D *view = (tView3D *)a;	// HYPOTHESIS: the argument is the 3D view (the slots called are tView3D's)

	if (vfunction6())
	{
		unsigned char blend = view->mEnableGlobalBlend(1);
		unsigned int shade = view->mSetShadeMode(3);
		unsigned int cull = view->mSetCullMode(0);
		fn_004f250b(view);
		view->mEnableGlobalBlend(blend);
		view->mSetCullMode(cull);
		view->mSetShadeMode(shade);
	}
}
