// Unit:      unsorted/fn_004F3000.cpp
// Functions: 0x004f316a to 0x004f367d, 5 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_004f324a_Object.h"
#include "unsorted/fn_008cc620_object.h"

float frand();
extern float g_0092f61c;	// HYPOTHESIS: the effects' clock
extern const float g_00795d30;
extern const float g_007aa264;	// HYPOTHESIS: the largest speed of a piece on each axis
extern const float g_007aa268;	// HYPOTHESIS: the largest turning speed
extern long g_00934128;	// HYPOTHESIS: the debris texture handle
extern bool g_00934188;

// HYPOTHESIS: the start time, two random angles at +0x10 and random velocities at +0x2c and +0x38.
// FUNCTION: STARFLEETOP 0x004f316a
fn_004f324a_Object::fn_004f324a_Object()
{
	float *f = (float *)pad_00;
	field_40 = 0;
	f[0] = g_0092f61c;
	f[4] = frand() * g_00795d30;
	f[5] = frand() * g_00795d30;
	f[14] = frand() * g_007aa268 * 2.0f - g_007aa268;
	f[15] = frand() * g_007aa268 * 2.0f - g_007aa268;
	f[11] = frand() * g_007aa264 * 2.0f - g_007aa264;
	f[12] = frand() * g_007aa264 * 2.0f - g_007aa264;
	f[13] = frand() * g_007aa264 * 2.0f - g_007aa264;
	if (!g_00934188)
	{
		g_00934128 = g_008cc620->vfunction2("assets/textures/debris1.bmp", 1, 0, 0);
		g_00934188 = true;
	}
}

// HYPOTHESIS: the piece keeps a position at +0x04 (inside the declared padding); the other two
// arguments are not used.
// FUNCTION: STARFLEETOP 0x004f3232
void fn_004f324a_Object::fn_004f3232(const tPoint3 &pos, long param_2, float param_3)
{
	tPoint3 *mine = (tPoint3 *)(pad_00 + 4);
	mine->x = pos.x;
	mine->y = pos.y;
	mine->z = pos.z;
}

#include "unsorted/fn_004f2d23_object.h"

// HYPOTHESIS: +0x00 is the start time, two points start at +0x04 and +0x10 and move with the
// velocities at +0x2c and +0x38; the results are at +0x18 and +0x24.
// FUNCTION: STARFLEETOP 0x004f324a
void fn_004f324a_Object::fn_004f324a()
{
	float *f = (float *)pad_00;
	f[9] = (g_0092f61c - f[0]) * f[14] + f[4];
	f[10] = (g_0092f61c - f[0]) * f[15] + f[5];
	f[6] = (g_0092f61c - f[0]) * f[11] + f[1];
	f[7] = (g_0092f61c - f[0]) * f[12] + f[2];
	f[8] = (g_0092f61c - f[0]) * f[13] + f[3];
}

extern tMatrix gMatrix_0092f5b8;
extern tMatrix gMatrix_00934130;
float fn_005050e2(float param_1);

// Draws the piece as two quads that cross each other, with one part of the debris texture.
// FUNCTION: STARFLEETOP 0x004f32a0
void fn_004f324a_Object::fn_004f32a0(tView3D *view)
{
	float *f = (float *)pad_00;

	view->mSetCameraMtx(gMatrix_0092f5b8);
	view->mSetModelMtx(gMatrix_00934130);
	unsigned char blend = view->mEnableGlobalBlend(1);
	unsigned int shade = view->mSetShadeMode(4);
	unsigned int cull = view->mSetCullMode(1);
	unsigned int winding = view->mSetWinding(7);

	// HYPOTHESIS: the angles about y and x are one aggregate; the original keeps both in memory.
	int angle[2];
	angle[0] = (int)f[9];
	angle[1] = (int)f[10];
	angle[0] &= 0x1fff;
	angle[1] &= 0x1fff;
	if (angle[0] < 0)
		angle[0] += 0x1000;
	if (angle[1] < 0)
		angle[1] += 0x1000;

	tMatrix model;
	model.mIdentity();
	model.mRotY(angle[0]);
	model.mRotX(angle[1]);
	model.mPostTranslate(f[6], f[7], f[8]);
	view->mSetModelMtx(model);
	view->mPrimitiveTexID(g_00934128);
	if (view->mBeginPrimitive((ePrimitiveType)7))
	{
		float u = fn_005050e2(0.0f);
		float v = fn_005050e2(220.0f);

		view->mVtxColor(1.0f, 1.0f, 1.0f);
		view->mVtxTexCoord(u, v);
		view->mVtxCoord(0.0f, 0.3f, 0.0f);
		view->mVtxTexCoord(u + 0.5f, v);
		view->mVtxCoord(0.0f, -0.3f, 0.0f);
		view->mVtxColor(1.0f, 1.0f, 1.0f);
		view->mVtxTexCoord(u + 0.5f, v + 0.32f);
		view->mVtxCoord(0.35f, -0.3f, 0.0f);
		view->mVtxTexCoord(u, v + 0.32f);
		view->mVtxCoord(0.35f, 0.3f, 0.0f);

		view->mVtxColor(1.0f, 1.0f, 1.0f);
		view->mVtxTexCoord(u, v);
		view->mVtxCoord(0.0f, 0.0f, 0.3f);
		view->mVtxTexCoord(u + 0.5f, v);
		view->mVtxCoord(0.0f, 0.0f, -0.3f);
		view->mVtxColor(1.0f, 1.0f, 1.0f);
		view->mVtxTexCoord(u + 0.5f, v + 0.32f);
		view->mVtxCoord(0.35f, 0.0f, -0.3f);
		view->mVtxTexCoord(u, v + 0.32f);
		view->mVtxCoord(0.35f, 0.0f, 0.3f);
		view->mEndPrimitive();
	}
	view->mEnableGlobalBlend(blend);
	view->mSetCullMode(cull);
	view->mSetWinding(winding);
	view->mSetShadeMode(shade);
	view->mSetCameraMtx(gMatrix_0092f5b8);
	view->mSetModelMtx(gMatrix_00934130);
}

// HYPOTHESIS: a factory; returned as an int like the effect factory 0x004f3eda.
// FUNCTION: STARFLEETOP 0x004f367d
int fn_004f367d()
{
	return (int)new fn_004f2d23_object;
}
