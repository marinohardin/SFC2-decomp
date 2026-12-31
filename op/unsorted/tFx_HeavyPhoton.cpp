// Unit:      unsorted/tFx_HeavyPhoton.cpp
// Functions: 0x004f616a to 0x004f63e3, 5 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#define tvectormath_mult_member
#include "Source/entity/entity_physical.h"
#include "unsorted/tFx_HeavyPhoton.h"
#include "unsorted/tApp3dBase.h"

void fn_00500b46( tMatrix *, tPoint3, float );
extern float g_0092f61c;
extern float g_00934690[4];	// one array, defined in unsorted/fn_004F6000.cpp
#define g_00934690 g_00934690[0]
#define g_00934694 (&g_00934690)[1]
#define g_00934698 (&g_00934690)[2]
#define g_0093469c (&g_00934690)[3]

float frand();
extern double g_007aa438;
extern float g_0093457c;
extern float g_00934580;

// FUNCTION: STARFLEETOP 0x004f616a
// FUNCTION: STARFLEETOP 0x004f6186
tFx_HeavyPhoton::~tFx_HeavyPhoton()
{
}

// HYPOTHESIS: the element's constructor, as 0x005008f4.
// FUNCTION: STARFLEETOP 0x004f6191
fn_004f6213_element::fn_004f6213_element()
{
	float a = frand() * 2.0f - 1.0f;
	float b = frand() * 2.0f - 1.0f;
	float c = frand() * 2.0f - 1.0f;
	*(float *)&m00[4] = b;
	*(float *)&m00[8] = a;
	*(float *)&m00[0] = c;
	double t = frand() * g_007aa438;
	*(float *)&m00[12] = t + t;
	*(float *)&m00[16] = (g_00934580 - g_0093457c) * frand() + g_0093457c;
	*(float *)&m00[20] = frand() * 4.0f;
}

// HYPOTHESIS: the element draws itself as a quad; its point is at 0 and the floats at 0xc, 0x10, 0x14.
// FUNCTION: STARFLEETOP 0x004f6213
void fn_004f6213_element::fn_004f6213( tObject_00413ac3_arg *renderer, tPoint3 pos )
{
	tMatrix a;
	fn_00500b46( &a, *(tPoint3 *)&m00[0], g_0092f61c * *(float *)&m00[16] + *(float *)&m00[12] );
	tMatrix b;
	b.mIdentity();
	b.mTranslate( pos.x, pos.y, pos.z );
	b.mMult( a );
	renderer->vfunction57( &b );
	float f2 = *(float *)&m00[20] * 0.1f;
	float f = *(float *)&m00[20] * 0.1f;
	renderer->vfunction76( 1.0f, 1.0f, 1.0f );
	renderer->vfunction67( 7 );
	renderer->vfunction73( g_00934690, g_00934694 );
	renderer->vfunction69( -f, 0.0f, 0.0f );
	renderer->vfunction73( g_00934698, g_00934694 );
	renderer->vfunction69( f, 0.0f, 0.0f );
	renderer->vfunction73( g_00934698, g_0093469c );
	renderer->vfunction69( f2, *(float *)&m00[20], 0.0f );
	renderer->vfunction73( g_00934690, g_0093469c );
	renderer->vfunction69( -f2, *(float *)&m00[20], 0.0f );
	renderer->vfunction68();
}

const float g_007aa444 = 0.8f;	// half the width of the quad
extern long g_00857b64;
extern tMatrix gMatrix_0092f5b8;
extern tMatrix gMatrix_00934588;
// HYPOTHESIS: 12 sets of texture coordinates, one per frame of the texture.
extern float g_009345d0[12][4];

// FUNCTION: STARFLEETOP 0x004f63e3
void tFx_HeavyPhoton::vfunction2(void *a)
{
	tView3D *view = (tView3D *)a;	// HYPOTHESIS: the argument is the 3D view (the slots called are tView3D's)
	if (!vfunction6() || !field_3c)
		return;

	view->mSetCameraMtx(gMatrix_00934588);
	view->mSetModelMtx(gMatrix_00934588);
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
	model.mRotZRadians((r - (int)r) * kPi * 2.0);
	model.mPostTranslate(pos.x, pos.y, pos.z);
	view->mSetModelMtx(model);

	view->mPrimitiveTexID(g_00857b64);
	view->mVtxColor(1.0f, 1.0f, 1.0f);
	view->mBeginPrimitive((ePrimitiveType)7);
	view->mVtxTexCoord(g_009345d0[frame][0], g_009345d0[frame][1]);
	view->mVtxCoord(-g_007aa444, -g_007aa444, 0.0f);
	view->mVtxTexCoord(g_009345d0[frame][2], g_009345d0[frame][1]);
	view->mVtxCoord(g_007aa444, -g_007aa444, 0.0f);
	view->mVtxTexCoord(g_009345d0[frame][2], g_009345d0[frame][3]);
	view->mVtxCoord(g_007aa444, g_007aa444, 0.0f);
	view->mVtxTexCoord(g_009345d0[frame][0], g_009345d0[frame][3]);
	view->mVtxCoord(-g_007aa444, g_007aa444, 0.0f);
	view->mEndPrimitive();

	view->mSetCameraMtx(gMatrix_0092f5b8);
	for (int i = 0; i < 16; i++)
		field_40[i].fn_004f6213((tObject_00413ac3_arg *)view, field_20);

	view->mSetShadeMode(shade);
	view->mSetCullMode(cull);
	view->mEnableGlobalBlend(blend);
	view->mSetCameraMtx(gMatrix_0092f5b8);
}
