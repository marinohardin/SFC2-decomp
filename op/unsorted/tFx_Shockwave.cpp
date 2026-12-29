//	tFx_Shockwave.cpp: tFx_Shockwave, a shockwave's effect.
// Unit:      unsorted/tFx_Shockwave.cpp
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)

#include "unsorted/tFx_Shockwave.h"
#include "unsorted/tApp3dBase.h"

// FUNCTION: STARFLEETOP 0x0050555a
tFx_Shockwave::tFx_Shockwave()
{
	field_20.mSet(0.0f, 0.0f, 0.0f);
	field_2c = 0.0f;
}

extern tMatrix gMatrix_0092f5b8;
extern tMatrix gMatrix_009676a8;	// HYPOTHESIS: an identity matrix
extern long g_0092f5fc;	// HYPOTHESIS: a texture handle
extern int gObject_0092f600;
extern float g_009676f0[4];	// HYPOTHESIS: the fading flash's texture corners (u, v, u, v)
extern float g_00967700[4];	// HYPOTHESIS: the same for the growing flash
extern float g_00967710[4];	// HYPOTHESIS: the same for a quarter of the ring

// Draws two flashes that face the camera, one that shrinks with the age and one that grows, then
// four quads around the point that grow with the age.
// FUNCTION: STARFLEETOP 0x00505580
void tFx_Shockwave::fn_00505580(class tView3D *view)
{
	float shade = 1.0f - field_2c;
	view->mVtxColor(shade, shade, shade);
	view->mSetCameraMtx(gMatrix_009676a8);
	view->mSetModelMtx(gMatrix_009676a8);
	tPoint3 pos;
	gMatrix_0092f5b8.mTransform(pos, field_20);
	view->mPrimitiveTexID(g_0092f5fc);
	if (view->mBeginPrimitive((ePrimitiveType)7))
	{
		float size = (1.0f - field_2c) * 20.0f;
		tPoint3 corner(pos.x - size, pos.y + size, pos.z);
		tPoint3 p0 = corner;
		corner.y = pos.y - size;
		tPoint3 p1 = corner;
		corner.x = pos.x + size;
		tPoint3 p2 = corner;
		corner.y = pos.y + size;
		tPoint3 p3 = corner;
		view->mVtxTexCoord(g_009676f0[0], g_009676f0[1]);
		view->mVtxCoord(p0);
		view->mVtxTexCoord(g_009676f0[2], g_009676f0[1]);
		view->mVtxCoord(p1);
		view->mVtxTexCoord(g_009676f0[2], g_009676f0[3]);
		view->mVtxCoord(p2);
		view->mVtxTexCoord(g_009676f0[0], g_009676f0[3]);
		view->mVtxCoord(p3);
		view->mEndPrimitive();
	}

	view->mPrimitiveTexID(gObject_0092f600);
	if (view->mBeginPrimitive((ePrimitiveType)7))
	{
		float size = field_2c * 80.0f;
		tPoint3 corner(pos.x - size, pos.y + size, pos.z);
		tPoint3 p0 = corner;
		corner.y = pos.y - size;
		tPoint3 p1 = corner;
		corner.x = pos.x + size;
		tPoint3 p2 = corner;
		corner.y = pos.y + size;
		tPoint3 p3 = corner;
		view->mVtxTexCoord(g_00967700[2], g_00967700[1]);
		view->mVtxCoord(p0);
		view->mVtxTexCoord(g_00967700[2], g_00967700[3]);
		view->mVtxCoord(p1);
		view->mVtxTexCoord(g_00967700[0], g_00967700[3]);
		view->mVtxCoord(p2);
		view->mVtxTexCoord(g_00967700[0], g_00967700[1]);
		view->mVtxCoord(p3);
		view->mEndPrimitive();
	}

	view->mSetCameraMtx(gMatrix_0092f5b8);
	tMatrix model;
	model.mTranslate(field_20.x, field_20.y, field_20.z);
	view->mSetModelMtx(model);
	float size = field_2c * 100.0f;
	float minus = -size;
	if (view->mBeginPrimitive((ePrimitiveType)7))
	{
		view->mVtxTexCoord(g_00967710[2], g_00967710[1]);
		view->mVtxCoord(0.0f, 0.0f, 0.0f);
		view->mVtxTexCoord(g_00967710[0], g_00967710[1]);
		view->mVtxCoord(0.0f, minus, 0.0f);
		view->mVtxTexCoord(g_00967710[0], g_00967710[3]);
		view->mVtxCoord(minus, minus, 0.0f);
		view->mVtxTexCoord(g_00967710[2], g_00967710[3]);
		view->mVtxCoord(minus, 0.0f, 0.0f);

		view->mVtxTexCoord(g_00967710[2], g_00967710[1]);
		view->mVtxCoord(0.0f, 0.0f, 0.0f);
		view->mVtxTexCoord(g_00967710[0], g_00967710[1]);
		view->mVtxCoord(0.0f, size, 0.0f);
		view->mVtxTexCoord(g_00967710[0], g_00967710[3]);
		view->mVtxCoord(minus, size, 0.0f);
		view->mVtxTexCoord(g_00967710[2], g_00967710[3]);
		view->mVtxCoord(minus, 0.0f, 0.0f);

		view->mVtxTexCoord(g_00967710[2], g_00967710[1]);
		view->mVtxCoord(0.0f, 0.0f, 0.0f);
		view->mVtxTexCoord(g_00967710[0], g_00967710[1]);
		view->mVtxCoord(0.0f, size, 0.0f);
		view->mVtxTexCoord(g_00967710[0], g_00967710[3]);
		view->mVtxCoord(size, size, 0.0f);
		view->mVtxTexCoord(g_00967710[2], g_00967710[3]);
		view->mVtxCoord(size, 0.0f, 0.0f);

		view->mVtxTexCoord(g_00967710[2], g_00967710[1]);
		view->mVtxCoord(0.0f, 0.0f, 0.0f);
		view->mVtxTexCoord(g_00967710[0], g_00967710[1]);
		view->mVtxCoord(0.0f, minus, 0.0f);
		view->mVtxTexCoord(g_00967710[0], g_00967710[3]);
		view->mVtxCoord(size, minus, 0.0f);
		view->mVtxTexCoord(g_00967710[2], g_00967710[3]);
		view->mVtxCoord(size, 0.0f, 0.0f);
		view->mEndPrimitive();
	}
}

// FUNCTION: STARFLEETOP 0x00505c97
void tFx_Shockwave::vfunction2(void *a)
{
	tView3D *view = (tView3D *)a;	// HYPOTHESIS: the argument is the 3D view (the slots called are tView3D's)

	if (vfunction6() && (view->mGetCaps() & 0x20))
	{
		unsigned char blend = view->mEnableGlobalBlend(1);
		unsigned int shade = view->mSetShadeMode(3);
		unsigned int cull = view->mSetCullMode(0);
		fn_00505580(view);
		view->mEnableGlobalBlend(blend);
		view->mSetCullMode(cull);
		view->mSetShadeMode(shade);
	}
}
