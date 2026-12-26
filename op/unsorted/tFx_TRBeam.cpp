//	tFx_TRBeam.cpp: tFx_TRBeam, a beam's effect.
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)

#include "unsorted/tFx_TRBeam.h"
#include "unsorted/tFx_ESGLance.h"
#include "unsorted/tApp3dBase.h"

// The class has no destructor of its own; the constructor below emits its vftable.
// FUNCTION: STARFLEETOP 0x004ec3e8 ??1tFx_TRBeam@@UAE@XZ

// FUNCTION: STARFLEETOP 0x004ed97d ??_GtFx_TRBeam@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x00508115
tFx_TRBeam::tFx_TRBeam()
{
	field_38 = 0.0f;
	field_3c = 1.0f;
}

// FUNCTION: STARFLEETOP 0x00508131
void tFx_ESGLance::vfunction12(const tPoint3 &p, const tPoint3 &p2, float a)
{
	vfunction5();
	field_20 = p;
	field_2c = p2;
	field_38 = a;
}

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
