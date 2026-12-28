// Unit:      unsorted/tFx_Shockwave2.cpp
// Functions: 0x005067ee to 0x00506e94, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tFx_Shockwave2.h"
#include "unsorted/tApp3dBase.h"

void fn_0050678f();	// 0x0050678f, defined in unsorted/fn_00506000.cpp

// FUNCTION: STARFLEETOP 0x005067ee
tFx_Shockwave2::tFx_Shockwave2()
{
	field_20.mSet( 0.0f, 0.0f, 0.0f );
	field_2c = 0.0f;
	fn_0050678f();
}

extern tMatrix gMatrix_0092f5b8;
extern tMatrix gMatrix_00967730;	// HYPOTHESIS: an identity matrix
extern float g_0092f61c;	// HYPOTHESIS: the effects' clock
extern long g_00967724;	// HYPOTHESIS: the first of two texture handles, 16 frames each
extern long g_0096772c;	// HYPOTHESIS: the ring's texture handle
extern float g_00967778[16][4];	// HYPOTHESIS: the explosion frames' texture corners (u, v, u, v)
extern float g_00967878[16][4];	// HYPOTHESIS: the same for the ring's frames

// Draws the explosion's frame for the age as a quad that faces the camera, then the ring's frame
// for the time as four quads around the point that grow with the age.
// FUNCTION: STARFLEETOP 0x00506836
void tFx_Shockwave2::fn_00506836(class tView3D *view)
{
	float shade = 1.0f - field_2c;
	view->mVtxColor(shade, shade, shade);
	view->mSetCameraMtx(gMatrix_00967730);
	view->mSetModelMtx(gMatrix_00967730);
	tPoint3 pos;
	gMatrix_0092f5b8.mTransform(pos, field_20);
	float age = field_2c * 15.0f;
	int frame = (int)(age * 32.0f);
	int texture = 0;
	if (frame >= 16)
	{
		texture = 1;
		frame -= 16;
	}
	view->mPrimitiveTexID((&g_00967724)[texture]);
	if (view->mBeginPrimitive((ePrimitiveType)7) && frame < 16)
	{
		float size = field_2c * 80.0f + 5.0f;
		tPoint3 corner(pos.x - size, pos.y + size, pos.z);
		tPoint3 p0 = corner;
		corner.y = pos.y - size;
		tPoint3 p1 = corner;
		corner.x = pos.x + size;
		tPoint3 p2 = corner;
		corner.y = pos.y + size;
		tPoint3 p3 = corner;
		view->mVtxTexCoord(g_00967778[frame][2], g_00967778[frame][1]);
		view->mVtxCoord(p0);
		view->mVtxTexCoord(g_00967778[frame][2], g_00967778[frame][3]);
		view->mVtxCoord(p1);
		view->mVtxTexCoord(g_00967778[frame][0], g_00967778[frame][3]);
		view->mVtxCoord(p2);
		view->mVtxTexCoord(g_00967778[frame][0], g_00967778[frame][1]);
		view->mVtxCoord(p3);
		view->mEndPrimitive();
	}

	view->mPrimitiveTexID(g_0096772c);
	view->mSetCameraMtx(gMatrix_0092f5b8);
	tMatrix model;
	model.mTranslate(field_20.x, field_20.y, field_20.z);
	view->mSetModelMtx(model);
	float size = field_2c * 100.0f + 3.0f;
	float minus = -size;
	if (view->mBeginPrimitive((ePrimitiveType)7))
	{
		float time = g_0092f61c * (4.0f / 3.0f);
		time -= (int)time;
		int ring = (int)(time < 1.0f ? time * 16.0f : 15.0f);
		view->mVtxTexCoord(g_00967878[ring][2], g_00967878[ring][3]);
		view->mVtxCoord(0.0f, 0.0f, 0.0f);
		view->mVtxTexCoord(g_00967878[ring][0], g_00967878[ring][3]);
		view->mVtxCoord(0.0f, minus, 0.0f);
		view->mVtxTexCoord(g_00967878[ring][0], g_00967878[ring][1]);
		view->mVtxCoord(minus, minus, 0.0f);
		view->mVtxTexCoord(g_00967878[ring][2], g_00967878[ring][1]);
		view->mVtxCoord(minus, 0.0f, 0.0f);

		view->mVtxTexCoord(g_00967878[ring][2], g_00967878[ring][3]);
		view->mVtxCoord(0.0f, 0.0f, 0.0f);
		view->mVtxTexCoord(g_00967878[ring][0], g_00967878[ring][3]);
		view->mVtxCoord(0.0f, size, 0.0f);
		view->mVtxTexCoord(g_00967878[ring][0], g_00967878[ring][1]);
		view->mVtxCoord(minus, size, 0.0f);
		view->mVtxTexCoord(g_00967878[ring][2], g_00967878[ring][1]);
		view->mVtxCoord(minus, 0.0f, 0.0f);

		view->mVtxTexCoord(g_00967878[ring][2], g_00967878[ring][3]);
		view->mVtxCoord(0.0f, 0.0f, 0.0f);
		view->mVtxTexCoord(g_00967878[ring][0], g_00967878[ring][3]);
		view->mVtxCoord(0.0f, size, 0.0f);
		view->mVtxTexCoord(g_00967878[ring][0], g_00967878[ring][1]);
		view->mVtxCoord(size, size, 0.0f);
		view->mVtxTexCoord(g_00967878[ring][2], g_00967878[ring][1]);
		view->mVtxCoord(size, 0.0f, 0.0f);

		view->mVtxTexCoord(g_00967878[ring][2], g_00967878[ring][3]);
		view->mVtxCoord(0.0f, 0.0f, 0.0f);
		view->mVtxTexCoord(g_00967878[ring][0], g_00967878[ring][3]);
		view->mVtxCoord(0.0f, minus, 0.0f);
		view->mVtxTexCoord(g_00967878[ring][0], g_00967878[ring][1]);
		view->mVtxCoord(size, minus, 0.0f);
		view->mVtxTexCoord(g_00967878[ring][2], g_00967878[ring][1]);
		view->mVtxCoord(size, 0.0f, 0.0f);
		view->mEndPrimitive();
	}
}

// FUNCTION: STARFLEETOP 0x00506e94
void tFx_Shockwave2::vfunction2(void *a)
{
	tView3D *view = (tView3D *)a;	// HYPOTHESIS: the argument is the 3D view (the slots called are tView3D's)

	if (vfunction6() && (view->mGetCaps() & 0x20))
	{
		unsigned char blend = view->mEnableGlobalBlend(1);
		unsigned int shade = view->mSetShadeMode(3);
		unsigned int cull = view->mSetCullMode(0);
		fn_00506836(view);
		view->mEnableGlobalBlend(blend);
		view->mSetCullMode(cull);
		view->mSetShadeMode(shade);
	}
}
