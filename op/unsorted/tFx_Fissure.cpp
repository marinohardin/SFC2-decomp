// Unit:      unsorted/tFx_Fissure.cpp
// Functions: 0x004f3c0d to 0x004f3c84, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

extern const float g_007aa2c0;

#include "unsorted/tFx_Fissure.h"
#include "unsorted/tFx_Corpses.h"
void fn_004f3be2();		// unsorted/fn_004F36FA.cpp: loads the rift texture once

// FUNCTION: STARFLEETOP 0x004f3c0d
tFx_Fissure::tFx_Fissure()
{
	field_20.mSet(0.0f, 0.0f, 0.0f);
	field_2c = 0.0f;
	fn_004f3be2();
}

// Folded: tFx_ProximityDetonation, tFx_Pulsar, tFx_Shockwave and others share this body.
// FUNCTION: STARFLEETOP 0x004f3c55
void tFx_Corpses::vfunction12(const tPoint3 &aPoint1, const tPoint3 &aPoint2, float aValue)
{
	vfunction5();
	field_20 = aPoint1;
	field_2c = aValue;
}


// FUNCTION: STARFLEETOP 0x004f3c7d
float tFx_Fissure::vfunction14()
{
    return g_007aa2c0;
}

#include "unsorted/tApp3dBase.h"

extern float g_0092f61c;
extern long g_00857a44;
extern tMatrix gMatrix_0092f5b8;
extern tMatrix gMatrix_00934190;
// HYPOTHESIS: 16 sets of texture coordinates. Frame times 16 selects four floats.
extern float g_009341d8[16][4];

// FUNCTION: STARFLEETOP 0x004f3c84
void tFx_Fissure::vfunction2(void *a)
{
	tView3D *view = (tView3D *)a;
	if (!vfunction6())
		return;

	view->mSetCameraMtx(gMatrix_00934190);
	view->mSetModelMtx(gMatrix_00934190);
	unsigned char blend = view->mEnableGlobalBlend(1);
	unsigned int shade = view->mSetShadeMode(3);
	unsigned int cull = view->mSetCullMode(0);

	float t = g_0092f61c * 2.0f;
	t -= (int)t;
	int frame = (int)(t < 1.0f ? t * 16.0f : 15.0f);
	tPoint3 pos = field_20;
	gMatrix_0092f5b8.mTransform(pos);
	view->mPrimitiveTexID(g_00857a44);
	view->mVtxColor(1.0f, 1.0f, 1.0f);
	view->mBeginPrimitive((ePrimitiveType)7);
	view->mVtxTexCoord(g_009341d8[frame][0], g_009341d8[frame][3]);
	view->mVtxCoord(pos.x - g_007aa2c0, pos.y - g_007aa2c0, pos.z);
	view->mVtxTexCoord(g_009341d8[frame][2], g_009341d8[frame][3]);
	view->mVtxCoord(pos.x + g_007aa2c0, pos.y - g_007aa2c0, pos.z);
	view->mVtxTexCoord(g_009341d8[frame][2], g_009341d8[frame][1]);
	view->mVtxCoord(pos.x + g_007aa2c0, pos.y + g_007aa2c0, pos.z);
	view->mVtxTexCoord(g_009341d8[frame][0], g_009341d8[frame][1]);
	view->mVtxCoord(pos.x - g_007aa2c0, pos.y + g_007aa2c0, pos.z);
	view->mEndPrimitive();

	view->mEnableGlobalBlend(blend);
	view->mSetCullMode(cull);
	view->mSetShadeMode(shade);
	view->mSetCameraMtx(gMatrix_0092f5b8);
}
