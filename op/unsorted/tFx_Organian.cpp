#include "unsorted/tFx_Organian.h"

// HYPOTHESIS: a float global at this address, not a literal.
extern float g_007aa800;

// FUNCTION: STARFLEETOP 0x004ffaf3
tFx_Organian::tFx_Organian()
{
	field_20.mSet( 0.0f, 0.0f, 0.0f );
	field_2c = 0.0f;
	fn_004ffac8();
}

// FUNCTION: STARFLEETOP 0x004ffb3b
float tFx_Organian::vfunction14()
{
	return g_007aa800;
}

#include "unsorted/tApp3dBase.h"

extern float g_0092f61c;	// HYPOTHESIS: the effects' clock
extern long g_00857f40;
extern tMatrix gMatrix_0092f5b8;
extern tMatrix gMatrix_009666e8;
// HYPOTHESIS: 32 sets of texture coordinates, four floats each (they end at the flag 0x00966930).
extern float g_00966730[32][4];

// FUNCTION: STARFLEETOP 0x004ffb42
void tFx_Organian::vfunction2(void *a)
{
	tView3D *view = (tView3D *)a;
	if (!vfunction6())
		return;

	view->mSetCameraMtx(gMatrix_009666e8);
	view->mSetModelMtx(gMatrix_009666e8);
	unsigned char blend = view->mEnableGlobalBlend(1);
	unsigned int shade = view->mSetShadeMode(3);
	unsigned int cull = view->mSetCullMode(0);

	float t = g_0092f61c * 0.8f;
	t -= (int)t;
	int frame = (int)(t < 1.0f ? t * 32.0f : 31.0f);
	tPoint3 pos = field_20;
	gMatrix_0092f5b8.mTransform(pos);
	view->mPrimitiveTexID(g_00857f40);
	view->mVtxColor(1.0f, 1.0f, 1.0f);
	view->mBeginPrimitive((ePrimitiveType)7);
	view->mVtxTexCoord(g_00966730[frame][0], g_00966730[frame][3]);
	view->mVtxCoord(pos.x - g_007aa800, pos.y - g_007aa800, pos.z);
	view->mVtxTexCoord(g_00966730[frame][2], g_00966730[frame][3]);
	view->mVtxCoord(pos.x + g_007aa800, pos.y - g_007aa800, pos.z);
	view->mVtxTexCoord(g_00966730[frame][2], g_00966730[frame][1]);
	view->mVtxCoord(pos.x + g_007aa800, pos.y + g_007aa800, pos.z);
	view->mVtxTexCoord(g_00966730[frame][0], g_00966730[frame][1]);
	view->mVtxCoord(pos.x - g_007aa800, pos.y + g_007aa800, pos.z);
	view->mEndPrimitive();

	view->mEnableGlobalBlend(blend);
	view->mSetCullMode(cull);
	view->mSetShadeMode(shade);
	view->mSetCameraMtx(gMatrix_0092f5b8);
}
