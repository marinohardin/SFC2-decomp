// Unit:      unsorted/fn_004ED97D.cpp
// Functions: 0x004ed97d to 0x004edc1e, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tFx_Corpses.h"
#include "unsorted/tApp3dBase.h"

extern float g_0092f61c;		// HYPOTHESIS: the effects' clock
extern tMatrix gMatrix_0092f5b8;
extern tMatrix gMatrix_0092f668;
extern float g_0092f6b0[2][8][4];	// HYPOTHESIS: a set of texture coordinates for each of 8 frames, in two rows
extern long g_008577b8;			// the splat texture
extern const float g_007a98c0;		// half the width of a corpse

// FUNCTION: STARFLEETOP 0x004ed999
void tFx_Corpses::vfunction2(void *a)
{
	tView3D *view = (tView3D *)a;
	if (!vfunction6())
		return;

	view->mSetCameraMtx(gMatrix_0092f668);
	view->mSetModelMtx(gMatrix_0092f668);
	unsigned char blend = view->mEnableGlobalBlend(1);
	unsigned int shade = view->mSetShadeMode(3);
	unsigned int cull = view->mSetCullMode(0);

	float time = g_0092f61c * 2.0f;
	time -= (int)time;
	int frame = (int)(time < 1.0f ? time * 8.0f : 7.0f);
	tPoint3 centre = field_20;

	view->mPrimitiveTexID(g_008577b8);
	view->mVtxColor(1.0f, 1.0f, 1.0f);
	view->mBeginPrimitive((ePrimitiveType)7);
	for (int i = 0; i < 60; i++)
	{
		tPoint3 pos = centre + field_30[i];
		gMatrix_0092f5b8.mTransform(pos);
		view->mVtxTexCoord(g_0092f6b0[i & 1][frame][0], g_0092f6b0[i & 1][frame][3]);
		view->mVtxCoord(pos.x - g_007a98c0, pos.y - g_007a98c0, pos.z);
		view->mVtxTexCoord(g_0092f6b0[i & 1][frame][2], g_0092f6b0[i & 1][frame][3]);
		view->mVtxCoord(pos.x + g_007a98c0, pos.y - g_007a98c0, pos.z);
		view->mVtxTexCoord(g_0092f6b0[i & 1][frame][2], g_0092f6b0[i & 1][frame][1]);
		view->mVtxCoord(pos.x + g_007a98c0, pos.y + g_007a98c0, pos.z);
		view->mVtxTexCoord(g_0092f6b0[i & 1][frame][0], g_0092f6b0[i & 1][frame][1]);
		view->mVtxCoord(pos.x - g_007a98c0, pos.y + g_007a98c0, pos.z);
	}
	view->mEndPrimitive();

	view->mEnableGlobalBlend(blend);
	view->mSetCullMode(cull);
	view->mSetShadeMode(shade);
	view->mSetCameraMtx(gMatrix_0092f5b8);
}

// FUNCTION: STARFLEETOP 0x004edc1e
tFx_Corpses *fn_004edc1e()
{
	return new tFx_Corpses;
}
