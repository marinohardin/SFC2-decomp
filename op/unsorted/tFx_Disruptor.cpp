// Unit:      unsorted/tFx_Disruptor.cpp
// Functions: 0x004ee046 to 0x004ee864, 5 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tFx_Disruptor.h"
#include "unsorted/fn_008cc620_object.h"
#include "unsorted/tApp3dBase.h"

extern float g_0092f7cc;	// HYPOTHESIS: the type (copied to the base's float)
extern long g_0092f7c4;
extern bool g_0092f8d0;
extern tMatrix gMatrix_0092f5b8;
extern tMatrix gMatrix_0092f7e8;
extern float g_0092f7c8;	// half the width of the burst at the bolt's middle
extern float g_0092f7d0;	// half the length of the bolt
extern float g_0092f830[4];	// the bolt's texture coordinates: u, v, u, v
extern float g_0092f840[4];	// the burst's texture coordinates: u, v, u, v
// MATCH-ONLY: each set is one array (one initializer); these names index it.
#define g_0092f834 (&g_0092f830)[1]
#define g_0092f838 (&g_0092f830)[2]
#define g_0092f83c (&g_0092f830)[3]
#define g_0092f830 (g_0092f830[0])
#define g_0092f844 (&g_0092f840)[1]
#define g_0092f848 (&g_0092f840)[2]
#define g_0092f84c (&g_0092f840)[3]
#define g_0092f840 (g_0092f840[0])

// Adding 1.5 * 2^23 leaves the rounded value in the low word of the float.
static const float kFloatToInt = 12582912.0f;	// 0x007a9910

// FUNCTION: STARFLEETOP 0x004ee046
tFx_Disruptor::tFx_Disruptor()
{
	field_0e = 0;
	field_10 = g_0092f7cc;
	if (!g_0092f8d0)
	{
		g_0092f7c4 = g_008cc620->vfunction2( "assets/textures/disruptor-burst.bmp", 1, 0, 0 );
		g_0092f8d0 = 1;
	}
}

// FUNCTION: STARFLEETOP 0x004ee0aa
// FUNCTION: STARFLEETOP 0x004ee0c6
tFx_Disruptor::~tFx_Disruptor()
{
}

// Draws the bolt as two crossed strips along its direction, then the burst facing the camera.
// FUNCTION: STARFLEETOP 0x004ee0d1
void tFx_Disruptor::fn_004ee0d1(const tMatrix &m, tView3D *view, tPoint3 p, tPoint3 p2)
{
	tPoint3 dir = p2;
	dir.mNormalize();
	tPoint3 up(0.0f, 0.0f, 1.0f);
	tPoint3 side = up % dir;
	up = side % dir;
	side.mNormalize();
	up.mNormalize();

	tMatrix facing(
		side.x, up.x, dir.x, 0.0f,
		side.y, up.y, dir.y, 0.0f,
		side.z, up.z, dir.z, 0.0f,
		0.0f, 0.0f, 0.0f, 1.0f);
	float angle = field_38 * 2097152.0f;
	angle += kFloatToInt;
	view->mSetCameraMtx(m);
	tMatrix mtx = facing;
	mtx.mPostTranslate(p.x, p.y, p.z);
	mtx.mRotZ(*(tAngle *)&angle);
	view->mSetModelMtx(mtx);
	view->mVtxColor(1.0f, 1.0f, 1.0f);

	view->mBeginPrimitive((ePrimitiveType)7);
	view->mVtxTexCoord(g_0092f830, g_0092f83c);
	view->mVtxCoord(-g_0092f7cc, 0.0f, -g_0092f7d0);
	view->mVtxTexCoord(g_0092f830, (g_0092f834 + g_0092f83c) * 0.5f);
	view->mVtxCoord(0.0f, 0.0f, -g_0092f7d0);
	view->mVtxTexCoord(g_0092f838, (g_0092f834 + g_0092f83c) * 0.5f);
	view->mVtxCoord(0.0f, 0.0f, g_0092f7d0);
	view->mVtxTexCoord(g_0092f838, g_0092f83c);
	view->mVtxCoord(-g_0092f7cc, 0.0f, g_0092f7d0);
	view->mVtxTexCoord(g_0092f830, (g_0092f834 + g_0092f83c) * 0.5f);
	view->mVtxCoord(0.0f, 0.0f, -g_0092f7d0);
	view->mVtxTexCoord(g_0092f830, g_0092f834);
	view->mVtxCoord(g_0092f7cc, 0.0f, -g_0092f7d0);
	view->mVtxTexCoord(g_0092f838, g_0092f834);
	view->mVtxCoord(g_0092f7cc, 0.0f, g_0092f7d0);
	view->mVtxTexCoord(g_0092f838, (g_0092f834 + g_0092f83c) * 0.5f);
	view->mVtxCoord(0.0f, 0.0f, g_0092f7d0);

	view->mVtxTexCoord(g_0092f830, g_0092f83c);
	view->mVtxCoord(0.0f, -g_0092f7cc, -g_0092f7d0);
	view->mVtxTexCoord(g_0092f830, (g_0092f834 + g_0092f83c) * 0.5f);
	view->mVtxCoord(0.0f, 0.0f, -g_0092f7d0);
	view->mVtxTexCoord(g_0092f838, (g_0092f834 + g_0092f83c) * 0.5f);
	view->mVtxCoord(0.0f, 0.0f, g_0092f7d0);
	view->mVtxTexCoord(g_0092f838, g_0092f83c);
	view->mVtxCoord(0.0f, -g_0092f7cc, g_0092f7d0);
	view->mVtxTexCoord(g_0092f830, (g_0092f834 + g_0092f83c) * 0.5f);
	view->mVtxCoord(0.0f, 0.0f, -g_0092f7d0);
	view->mVtxTexCoord(g_0092f830, g_0092f834);
	view->mVtxCoord(0.0f, g_0092f7cc, -g_0092f7d0);
	view->mVtxTexCoord(g_0092f838, g_0092f834);
	view->mVtxCoord(0.0f, g_0092f7cc, g_0092f7d0);
	view->mVtxTexCoord(g_0092f838, (g_0092f834 + g_0092f83c) * 0.5f);
	view->mVtxCoord(0.0f, 0.0f, g_0092f7d0);
	view->mEndPrimitive();

	float half = g_0092f7d0 * 0.5f;
	view->mSetCameraMtx(gMatrix_0092f7e8);
	view->mSetModelMtx(gMatrix_0092f7e8);
	tPoint3 pos = p + dir * half;
	m.mTransform(pos);
	view->mBeginPrimitive((ePrimitiveType)7);
	view->mVtxTexCoord(g_0092f840, g_0092f844);
	view->mVtxCoord(pos.x - g_0092f7c8, pos.y - g_0092f7c8, pos.z);
	view->mVtxTexCoord(g_0092f848, g_0092f844);
	view->mVtxCoord(pos.x + g_0092f7c8, pos.y - g_0092f7c8, pos.z);
	view->mVtxTexCoord(g_0092f848, g_0092f84c);
	view->mVtxCoord(pos.x + g_0092f7c8, pos.y + g_0092f7c8, pos.z);
	view->mVtxTexCoord(g_0092f840, g_0092f84c);
	view->mVtxCoord(pos.x - g_0092f7c8, pos.y + g_0092f7c8, pos.z);
	view->mEndPrimitive();
}

// FUNCTION: STARFLEETOP 0x004ee864
void tFx_Disruptor::vfunction2(void *a)
{
	tView3D *view = (tView3D *)a;	// HYPOTHESIS: the argument is the 3D view (the slots called are tView3D's)

	if (vfunction6() && field_3c)
	{
		view->mSetCameraMtx(gMatrix_0092f5b8);
		unsigned char blend = view->mEnableGlobalBlend(1);
		unsigned int shade = view->mSetShadeMode(5);
		unsigned int cull = view->mSetCullMode(0);
		view->mPrimitiveTexID(g_0092f7c4);
		fn_004ee0d1(gMatrix_0092f5b8, view, field_20, field_2c);
		view->mEnableGlobalBlend(blend);
		view->mSetCullMode(cull);
		view->mSetShadeMode(shade);
		view->mSetCameraMtx(gMatrix_0092f5b8);
	}
}

// FUNCTION: STARFLEETOP 0x004f6ea7
void tFx_Disruptor::vfunction12(const tPoint3 &p, const tPoint3 &p2, float a)
{
	vfunction5();
	field_20 = p;
	field_2c = p2;
	field_38 = a;
	field_14 = field_20;
}
