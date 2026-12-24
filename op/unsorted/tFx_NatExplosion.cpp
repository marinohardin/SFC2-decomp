// Unit:      unsorted/tFx_NatExplosion.cpp
// Functions: 0x004fed50 to 0x004fef80, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tFx_NatExplosion.h"
#include "unsorted/tApp3dBase.h"

extern long g_00946534;	// the first of two texture ids
extern tMatrix gMatrix_0092f5b8;
extern tMatrix gMatrix_00946540;
// HYPOTHESIS: 16 sets of texture coordinates, one for each frame of a texture.
extern float g_00946588[16][4];

void fn_004fed0a();	// 0x004fed0a, defined in unsorted/fn_004FE832.cpp

// FUNCTION: STARFLEETOP 0x004fed50
tFx_NatExplosion::tFx_NatExplosion()
{
	field_20.mSet( 0.0f, 0.0f, 0.0f );
	field_2c = 0.0f;
	fn_004fed0a();
}

// FUNCTION: STARFLEETOP 0x004fed98
void tFx_NatExplosion::fn_004fed98(tView3D *view)
{
	float shade = 1.0f - field_2c;
	view->mVtxColor(shade, shade, shade);
	view->mSetCameraMtx(gMatrix_00946540);
	view->mSetModelMtx(gMatrix_00946540);

	tPoint3 pos;
	gMatrix_0092f5b8.mTransform(pos, field_20);

	float time = field_2c * 20.0f;
	int frame = (int)(time * 32.0f);
	int texture = 0;
	if (frame >= 16)
	{
		texture = 1;
		frame -= 16;
	}
	view->mPrimitiveTexID((&g_00946534)[texture]);
	if (view->mBeginPrimitive((ePrimitiveType)7) && frame < 16)
	{
		float size = field_2c * 160.0f + 10.0f;
		tPoint3 corner(pos.x - size, pos.y + size, pos.z);
		tPoint3 a(corner);
		corner.y = pos.y - size;
		tPoint3 b(corner);
		corner.x = pos.x + size;
		tPoint3 c(corner);
		corner.y = pos.y + size;
		tPoint3 d(corner);
		view->mVtxTexCoord(g_00946588[frame][2], g_00946588[frame][1]);
		view->mVtxCoord(a);
		view->mVtxTexCoord(g_00946588[frame][2], g_00946588[frame][3]);
		view->mVtxCoord(b);
		view->mVtxTexCoord(g_00946588[frame][0], g_00946588[frame][3]);
		view->mVtxCoord(c);
		view->mVtxTexCoord(g_00946588[frame][0], g_00946588[frame][1]);
		view->mVtxCoord(d);
		view->mEndPrimitive();
	}
	view->mSetCameraMtx(gMatrix_0092f5b8);
}

// FUNCTION: STARFLEETOP 0x004fef80
void tFx_NatExplosion::vfunction2(void *a)
{
	tView3D *view = (tView3D *)a;	// HYPOTHESIS: the argument is the 3D view (the slots called are tView3D's)

	if (vfunction6() && (view->mGetCaps() & 0x20))
	{
		unsigned char blend = view->mEnableGlobalBlend(1);
		unsigned int shade = view->mSetShadeMode(3);
		unsigned int cull = view->mSetCullMode(0);
		fn_004fed98(view);
		view->mEnableGlobalBlend(blend);
		view->mSetCullMode(cull);
		view->mSetShadeMode(shade);
	}
}
