// Unit:      unsorted/tFx_DisruptorMuzzleFlash.cpp

#include "unsorted/tFx_DisruptorMuzzleFlash.h"
#include "unsorted/fn_008cc620_object.h"
#include "unsorted/tApp3dBase.h"

extern float g_0092f61c;
extern float g_007a9928;	// HYPOTHESIS: the type (copied to the base's float; 1.5)
extern long g_0092f7bc;
extern bool g_0092f8d1;
extern tMatrix gMatrix_0092f5b8;
extern tMatrix gMatrix_0092f7e8;
// HYPOTHESIS: sets of four texture coordinates, one per frame.
extern float g_0092f850[][4];

// FUNCTION: STARFLEETOP 0x004ee98c
tFx_DisruptorMuzzleFlash::tFx_DisruptorMuzzleFlash(tBmpSurf *bmp)
{
	field_34 = g_0092f61c;
	field_30 = bmp;
	field_0e = 0;
	field_10 = g_007a9928;
	if (!g_0092f8d1)
	{
		g_0092f7bc = g_008cc620->vfunction2( "assets/textures/disruptor-burst.bmp", 1, 0, 0 );
		g_0092f8d1 = 1;
	}
}

// FUNCTION: STARFLEETOP 0x004eea01
void tFx_DisruptorMuzzleFlash::vfunction11()
{
	field_38 = false;
}

// The destructor has no statements of its own: 0x004eea22 only stores the vftable and goes on
// to tFx_Base's destructor.
// FUNCTION: STARFLEETOP 0x004eea06
// FUNCTION: STARFLEETOP 0x004eea22
tFx_DisruptorMuzzleFlash::~tFx_DisruptorMuzzleFlash()
{
}

// FUNCTION: STARFLEETOP 0x004eea2d
void tFx_DisruptorMuzzleFlash::vfunction2(void *a)
{
	tView3D *view = (tView3D *)a;
	if (!vfunction6() || !field_38)
		return;

	view->mSetCameraMtx(gMatrix_0092f5b8);
	unsigned char blend = view->mEnableGlobalBlend(1);
	unsigned int shade = view->mSetShadeMode(5);
	unsigned int cull = view->mSetCullMode(0);
	view->mPrimitiveTexID(g_0092f7bc);

	tPoint3 pos = field_20;
	gMatrix_0092f5b8.mTransform(pos);
	view->mSetCameraMtx(gMatrix_0092f7e8);
	view->mSetModelMtx(gMatrix_0092f7e8);
	view->mVtxColor(1.0f, 1.0f, 1.0f);

	// HYPOTHESIS: the word at +0x30 (the constructor's argument) is the flash's duration here.
	float t = g_0092f61c - field_34;
	t = t < *(float *)&field_30 ? t / *(float *)&field_30 : 1.0f;
	if (t < 1.0f)
	{
		int frame = (int)(t * 8.0f);
		view->mPrimitiveTexID(g_0092f7bc);
		view->mBeginPrimitive((ePrimitiveType)7);
		view->mVtxTexCoord(g_0092f850[frame][0], g_0092f850[frame][1]);
		view->mVtxCoord(pos.x - g_007a9928, pos.y - g_007a9928, pos.z);
		view->mVtxTexCoord(g_0092f850[frame][2], g_0092f850[frame][1]);
		view->mVtxCoord(pos.x + g_007a9928, pos.y - g_007a9928, pos.z);
		view->mVtxTexCoord(g_0092f850[frame][2], g_0092f850[frame][3]);
		view->mVtxCoord(pos.x + g_007a9928, pos.y + g_007a9928, pos.z);
		view->mVtxTexCoord(g_0092f850[frame][0], g_0092f850[frame][3]);
		view->mVtxCoord(pos.x - g_007a9928, pos.y + g_007a9928, pos.z);
		view->mEndPrimitive();
	}

	view->mEnableGlobalBlend(blend);
	view->mSetCullMode(cull);
	view->mSetShadeMode(shade);
	view->mSetCameraMtx(gMatrix_0092f5b8);
}

// FUNCTION: STARFLEETOP 0x004fd8e3
bool tFx_DisruptorMuzzleFlash::vfunction9()
{
	return field_38;
}
