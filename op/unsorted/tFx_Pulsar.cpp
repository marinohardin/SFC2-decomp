// Unit:      unsorted/tFx_Pulsar.cpp
// Functions: 0x00505133 to 0x00505182, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tFx_Pulsar.h"

void fn_005050ed();	// 0x005050ed, defined in unsorted/fn_00505000.cpp

extern const float g_007aab38;	// half the width of the pulsar

// FUNCTION: STARFLEETOP 0x00505133
tFx_Pulsar::tFx_Pulsar()
{
	field_20.mSet( 0.0f, 0.0f, 0.0f );
	field_2c = 0.0f;
	fn_005050ed();
}

// Slot 13 of the vftable.
// FUNCTION: STARFLEETOP 0x0050517b
float tFx_Pulsar::vfunction14()
{
	return g_007aab38;
}

#include "unsorted/tApp3dBase.h"

extern float g_0092f61c;
extern long g_0085829c;
extern long g_008582a0;
extern tMatrix gMatrix_0092f5b8;
extern tMatrix gMatrix_00967550;
// HYPOTHESIS: 16 sets of texture coordinates, used with either of the two textures. Frame times
// 16 selects four floats.
extern float g_00967598[16][4];

// FUNCTION: STARFLEETOP 0x00505182
void tFx_Pulsar::vfunction2(void *a)
{
	tView3D *view = (tView3D *)a;
	if (!vfunction6())
		return;

	view->mSetCameraMtx(gMatrix_00967550);
	view->mSetModelMtx(gMatrix_00967550);
	unsigned char blend = view->mEnableGlobalBlend(1);
	unsigned int shade = view->mSetShadeMode(3);
	unsigned int cull = view->mSetCullMode(0);

	float t = g_0092f61c * 0.8f;
	t -= (int)t;
	int frame = (int)(t < 1.0f ? t * 32.0f : 31.0f);
	tPoint3 pos = field_20;
	gMatrix_0092f5b8.mTransform(pos);
	if (frame > 16)
	{
		frame -= 16;
		view->mPrimitiveTexID(g_008582a0);
	}
	else
		view->mPrimitiveTexID(g_0085829c);
	view->mVtxColor(1.0f, 1.0f, 1.0f);
	view->mBeginPrimitive((ePrimitiveType)7);
	view->mVtxTexCoord(g_00967598[frame][0], g_00967598[frame][3]);
	view->mVtxCoord(pos.x - g_007aab38, pos.y - g_007aab38, pos.z);
	view->mVtxTexCoord(g_00967598[frame][2], g_00967598[frame][3]);
	view->mVtxCoord(pos.x + g_007aab38, pos.y - g_007aab38, pos.z);
	view->mVtxTexCoord(g_00967598[frame][2], g_00967598[frame][1]);
	view->mVtxCoord(pos.x + g_007aab38, pos.y + g_007aab38, pos.z);
	view->mVtxTexCoord(g_00967598[frame][0], g_00967598[frame][1]);
	view->mVtxCoord(pos.x - g_007aab38, pos.y + g_007aab38, pos.z);
	view->mEndPrimitive();

	view->mEnableGlobalBlend(blend);
	view->mSetCullMode(cull);
	view->mSetShadeMode(shade);
	view->mSetCameraMtx(gMatrix_0092f5b8);
}
