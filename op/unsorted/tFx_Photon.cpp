// Unit:      unsorted/tFx_Photon.cpp
// Functions: 0x005008cd to 0x00500c30, 6 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tFx_Photon.h"

// FUNCTION: STARFLEETOP 0x005008cd
// FUNCTION: STARFLEETOP 0x005008e9
tFx_Photon::~tFx_Photon()
{
}

#include "unsorted/tApp3dBase.h"

extern const float g_007aa8d4;	// 0.8f
extern float g_0092f61c;
extern long g_00857fc4;
extern tMatrix gMatrix_0092f5b8;
extern tMatrix gMatrix_009669a8;
// HYPOTHESIS: 12 sets of texture coordinates, one per frame of the texture.
extern float g_009669f0[12][4];

// FUNCTION: STARFLEETOP 0x00500c30
void tFx_Photon::vfunction2(void *a)
{
	tView3D *view = (tView3D *)a;	// HYPOTHESIS: the argument is the 3D view (the slots called are tView3D's)
	if (!vfunction6() || !field_3c)
		return;

	view->mSetCameraMtx(gMatrix_009669a8);
	view->mSetModelMtx(gMatrix_009669a8);
	unsigned char blend = view->mEnableGlobalBlend(1);
	unsigned int cull = view->mSetCullMode(0);
	unsigned int shade = view->mSetShadeMode(3);

	tPoint3 pos = field_20;
	gMatrix_0092f5b8.mTransform(pos);

	float t = g_0092f61c * 2.0f;
	t -= (int)t;
	int frame = (int)(t < 1.0f ? t * 12.0f : 11.0f);
	float r = g_0092f61c * 8.0f;
	tMatrix model;
	model.mIdentity();
	model.mRotZRadians(2.0 * ((r - (int)r) * 3.14159265359));
	model.mPostTranslate(pos.x, pos.y, pos.z);
	view->mSetModelMtx(model);

	view->mPrimitiveTexID(g_00857fc4);
	view->mVtxColor(1.0f, 1.0f, 1.0f);
	view->mBeginPrimitive((ePrimitiveType)7);
	view->mVtxTexCoord(g_009669f0[frame][0], g_009669f0[frame][1]);
	view->mVtxCoord(-g_007aa8d4, -g_007aa8d4, 0.0f);
	view->mVtxTexCoord(g_009669f0[frame][2], g_009669f0[frame][1]);
	view->mVtxCoord(g_007aa8d4, -g_007aa8d4, 0.0f);
	view->mVtxTexCoord(g_009669f0[frame][2], g_009669f0[frame][3]);
	view->mVtxCoord(g_007aa8d4, g_007aa8d4, 0.0f);
	view->mVtxTexCoord(g_009669f0[frame][0], g_009669f0[frame][3]);
	view->mVtxCoord(-g_007aa8d4, g_007aa8d4, 0.0f);
	view->mEndPrimitive();

	view->mSetCameraMtx(gMatrix_0092f5b8);
	for (int i = 0; i < 16; i++)
		field_40[i].fn_00500976((tObject_00413ac3_arg *)view, field_20);

	view->mSetShadeMode(shade);
	view->mSetCullMode(cull);
	view->mEnableGlobalBlend(blend);
	view->mSetCameraMtx(gMatrix_0092f5b8);
}
