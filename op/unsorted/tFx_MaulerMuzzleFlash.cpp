// Unit:      unsorted/tFx_MaulerMuzzleFlash.cpp
// Functions: 0x004fd86e to 0x004fd90e, 5 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tFx_Base.h"
#include "unsorted/tApp3dBase.h"
#include "unsorted/fn_008cc620_object.h"

// Slot 2 reads the members after the base; tFx_DisruptorMuzzleFlash has the same layout.
class tFx_MaulerMuzzleFlash : public tFx_Base
{
public:
	tFx_MaulerMuzzleFlash(float duration);
	virtual ~tFx_MaulerMuzzleFlash();
	virtual void vfunction2(void *a);

	tPoint3		field_20;
	float		field_2c;	// HYPOTHESIS: the type (no matched function reads it)
	float		field_30;	// HYPOTHESIS: the flash's duration (slot 2 divides the elapsed time by it)
	float		field_34;	// HYPOTHESIS: the start time (slot 2 subtracts it from the global at 0x0092f61c)
	bool		field_38;	// HYPOTHESIS: the type (slot 2 draws only when it is set)
};

extern const float g_007aa6ac;	// 3.5f
extern float g_0092f61c;
extern long g_0094622c;
extern tMatrix gMatrix_0092f5b8;
extern tMatrix gMatrix_00946250;
// HYPOTHESIS: 16 sets of texture coordinates. Frame times 16 selects four floats.
extern float g_00946298[16][4];
extern bool g_00946398;

// FUNCTION: STARFLEETOP 0x004fd86e
tFx_MaulerMuzzleFlash::tFx_MaulerMuzzleFlash(float duration)
{
	field_34 = g_0092f61c;
	field_30 = duration;
	field_0e = 0;
	field_10 = g_007aa6ac;
	if (!g_00946398)
	{
		g_0094622c = g_008cc620->vfunction2( "assets/textures/mauler-flash_2.bmp", 1, 0, 0 );
		g_00946398 = 1;
	}
}

// FUNCTION: STARFLEETOP 0x004fd8e7
// FUNCTION: STARFLEETOP 0x004fd903
tFx_MaulerMuzzleFlash::~tFx_MaulerMuzzleFlash()
{
}

// FUNCTION: STARFLEETOP 0x004fd90e
void tFx_MaulerMuzzleFlash::vfunction2(void *a)
{
	tView3D *view = (tView3D *)a;
	if (!vfunction6() || !field_38)
		return;

	view->mSetCameraMtx(gMatrix_0092f5b8);
	unsigned char blend = view->mEnableGlobalBlend(1);
	unsigned int shade = view->mSetShadeMode(5);
	unsigned int cull = view->mSetCullMode(0);
	view->mPrimitiveTexID(g_0094622c);

	tPoint3 pos = field_20;
	gMatrix_0092f5b8.mTransform(pos);
	view->mSetCameraMtx(gMatrix_00946250);
	view->mSetModelMtx(gMatrix_00946250);
	view->mVtxColor(1.0f, 1.0f, 1.0f);

	float t = g_0092f61c - field_34;
	t = t < field_30 ? t / field_30 : 1.0f;
	if (t < 1.0f)
	{
		int frame = (int)(t * 16.0f);
		view->mPrimitiveTexID(g_0094622c);
		view->mBeginPrimitive((ePrimitiveType)7);
		view->mVtxTexCoord(g_00946298[frame][0], g_00946298[frame][1]);
		view->mVtxCoord(pos.x - g_007aa6ac, pos.y - g_007aa6ac, pos.z);
		view->mVtxTexCoord(g_00946298[frame][2], g_00946298[frame][1]);
		view->mVtxCoord(pos.x + g_007aa6ac, pos.y - g_007aa6ac, pos.z);
		view->mVtxTexCoord(g_00946298[frame][2], g_00946298[frame][3]);
		view->mVtxCoord(pos.x + g_007aa6ac, pos.y + g_007aa6ac, pos.z);
		view->mVtxTexCoord(g_00946298[frame][0], g_00946298[frame][3]);
		view->mVtxCoord(pos.x - g_007aa6ac, pos.y + g_007aa6ac, pos.z);
		view->mEndPrimitive();
	}

	view->mEnableGlobalBlend(blend);
	view->mSetCullMode(cull);
	view->mSetShadeMode(shade);
	view->mSetCameraMtx(gMatrix_0092f5b8);
}
