#include "unsorted/tFx_Base.h"

void fn_004f094f();
float fn_004dda6f(int aValue);
float fn_004dda7b();
extern float g_0092f61c;	// HYPOTHESIS: the effects' clock

#include "unsorted/tFx_ESG.h"
















// The class was a stand-in with its own slots; empty lines keep the line numbers.









// FUNCTION: STARFLEETOP 0x004f0960
tFx_ESG::tFx_ESG(float a, int b)
{
	fn_004f094f();
	field_34 = 1.0f - fn_004dda7b() / (fn_004dda6f(b) + fn_004dda7b());
	field_0e = 1;
	field_10 = a;
	field_20 = g_0092f61c;
}

// FUNCTION: STARFLEETOP 0x004f09d3
void tFx_ESG::vfunction12(const tPoint3 &p, const tPoint3 &p2, float a)
{
	vfunction5();
	field_24 = p;
	field_14 = field_24;
	field_30 = a;
}

#include <math.h>
#include "unsorted/tApp3dBase.h"

extern int g_0092f604;
extern tMatrix gMatrix_00933ab0;
extern float g_00933aa0;
extern float g_00933aa4;
extern float g_00933aa8;
extern const float g_007aa120;

float fn_004f0944(float value);
extern const float g_0079836c;
extern const float g_0079837c;
extern const float g_007a0a84;
extern const float g_007a0a8c;
extern const float g_007a0b64;
extern const float g_007a1628;
extern const float g_007a162c;
extern const float g_007a1630;
extern const float g_007a1634;

// MATCH-ONLY: the original stores the number from a dynamic initializer, which a constant
// expression does not give; an inline call does.
static inline float fn_emit_00933aa8(float count)
{
	return 1.0f / count;
}

// MATCH-ONLY: the initial values are macros because the manifest tool reads a global's definition
// only when its line holds no brace or parenthesis.
#define g_00933aa8_VALUE fn_emit_00933aa8( 32.0f )
#define g_00933aa4_VALUE fn_004f0944( g_0079837c )
#define g_00933aa0_VALUE fn_004f0944( g_007a1634 )

#define g_00933af8_VALUE { \
	{ fn_004f0944( 1.0f ), fn_004f0944( g_007a1628 ), fn_004f0944( g_007a1630 ), fn_004f0944( g_007a0a84 ) }, \
	{ fn_004f0944( g_007a0a8c ), fn_004f0944( g_007a1628 ), fn_004f0944( g_007a0b64 ), fn_004f0944( g_007a0a84 ) }, \
	{ fn_004f0944( g_007a162c ), fn_004f0944( g_007a1628 ), fn_004f0944( g_0079836c ), fn_004f0944( g_007a0a84 ) }, \
	{ fn_004f0944( g_007a0a84 ), fn_004f0944( g_007a1628 ), fn_004f0944( g_007a1628 ), fn_004f0944( g_007a0a84 ) }, \
	{ fn_004f0944( 1.0f ), fn_004f0944( g_0079836c ), fn_004f0944( g_007a1630 ), fn_004f0944( g_007a162c ) }, \
	{ fn_004f0944( g_007a0a8c ), fn_004f0944( g_0079836c ), fn_004f0944( g_007a0b64 ), fn_004f0944( g_007a162c ) }, \
	{ fn_004f0944( g_007a162c ), fn_004f0944( g_0079836c ), fn_004f0944( g_0079836c ), fn_004f0944( g_007a162c ) }, \
	{ fn_004f0944( g_007a0a84 ), fn_004f0944( g_0079836c ), fn_004f0944( g_007a1628 ), fn_004f0944( g_007a162c ) }, \
	{ fn_004f0944( 1.0f ), fn_004f0944( g_007a0b64 ), fn_004f0944( g_007a1630 ), fn_004f0944( g_007a0a8c ) }, \
	{ fn_004f0944( g_007a0a8c ), fn_004f0944( g_007a0b64 ), fn_004f0944( g_007a0b64 ), fn_004f0944( g_007a0a8c ) }, \
	{ fn_004f0944( g_007a162c ), fn_004f0944( g_007a0b64 ), fn_004f0944( g_0079836c ), fn_004f0944( g_007a0a8c ) }, \
	{ fn_004f0944( g_007a0a84 ), fn_004f0944( g_007a0b64 ), fn_004f0944( g_007a1628 ), fn_004f0944( g_007a0a8c ) }, \
	{ fn_004f0944( 1.0f ), fn_004f0944( g_007a1630 ), fn_004f0944( g_007a1630 ), fn_004f0944( 1.0f ) }, \
	{ fn_004f0944( g_007a0a8c ), fn_004f0944( g_007a1630 ), fn_004f0944( g_007a0b64 ), fn_004f0944( 1.0f ) }, \
	{ fn_004f0944( g_007a162c ), fn_004f0944( g_007a1630 ), fn_004f0944( g_0079836c ), fn_004f0944( 1.0f ) }, \
	{ fn_004f0944( g_007a0a84 ), fn_004f0944( g_007a1630 ), fn_004f0944( g_007a1628 ), fn_004f0944( 1.0f ) } }
// HYPOTHESIS: the ring's texture coordinates (u, v, u, v), one set for each of its sixteen frames;
// one initializer stores them all.
// FUNCTION: STARFLEETOP 0x004f0a12
float g_00933af8[16][4] = g_00933af8_VALUE;

// The second (u, v) pair of each frame, at 0x00933b00, which 0x004f0f3d reads.
#define g_00933b00 ( (float (*)[4])&g_00933af8[0][2] )

// HYPOTHESIS: the angle between two of the ring's corners, in half revolutions.
// FUNCTION: STARFLEETOP 0x004f0efa
float g_00933aa8 = g_00933aa8_VALUE;

// HYPOTHESIS: the texture radius of the ring's outer edge.
// FUNCTION: STARFLEETOP 0x004f0f0a
float g_00933aa4 = g_00933aa4_VALUE;

// HYPOTHESIS: the texture radius of the ring's inner edge.
// FUNCTION: STARFLEETOP 0x004f0f26
float g_00933aa0 = g_00933aa0_VALUE;

// HYPOTHESIS: one revolution is twice the segment angle in radians.
static inline double SectorAngle(int index)
{
	double half = index * g_00933aa8 * 3.14159265359;
	return half + half;
}

// HYPOTHESIS: the slots are tView3D's. Draw eight sectors in each
// quadrant, using the same texture coordinates for each reflection.
// FUNCTION: STARFLEETOP 0x004f0f3d
void tFx_ESG::vfunction2(void *a)
{
	tView3D *view = (tView3D *)a;
	if (!view || field_30 < field_34)
		return;
	int radius = (int)field_10;
	if (radius <= 0)
		return;
	tMatrix camera = view->mGetCameraMtx();
	view->mSetModelMtx(gMatrix_00933ab0);

	float t = g_0092f61c * (5.0f / 3.0f);
	t -= (int)t;
	int frame = (int)(t < 1.0f ? t * 16.0f : 15.0f);
	float angle = (float)-((g_0092f61c * (1.0f / 48.0f) - (int)(g_0092f61c * (1.0f / 48.0f))) * 3.14159265359);
	unsigned char blend = view->mEnableGlobalBlend(1);
	unsigned int shade = view->mSetShadeMode(3);
	unsigned int cull = view->mSetCullMode(0);

	tPoint3 pos = field_14;
	tMatrix model;
	model.mIdentity();
	model.mTranslate(pos.x, pos.y, 0.0f);
	model.mRotZRadians(angle);
	view->mSetModelMtx(model);
	view->mPrimitiveTexID(g_0092f604);
	view->mVtxColor(1.0f, 1.0f, 1.0f);
	view->mBeginPrimitive((ePrimitiveType)7);
	for (int i = 0; i < 8; ++i)
	{
		float c0 = cos(SectorAngle(i));
		float s0 = sin(SectorAngle(i));
		float c1 = cos(SectorAngle(i + 1));
		float s1 = sin(SectorAngle(i + 1));

		view->mVtxTexCoord(g_00933b00[frame][0] - g_00933aa4 * c0, g_00933b00[frame][1] + g_00933aa4 * s0);
		view->mVtxCoord(c0 * radius, s0 * radius, 0.0f);
		view->mVtxTexCoord(g_00933b00[frame][0] - g_00933aa4 * c1, g_00933b00[frame][1] + g_00933aa4 * s1);
		view->mVtxCoord(c1 * radius, s1 * radius, 0.0f);
		view->mVtxTexCoord(g_00933b00[frame][0] - g_00933aa0 * c1, g_00933b00[frame][1] + g_00933aa0 * s1);
		view->mVtxCoord((radius - g_007aa120) * c1, (radius - g_007aa120) * s1, 0.0f);
		view->mVtxTexCoord(g_00933b00[frame][0] - g_00933aa0 * c0, g_00933b00[frame][1] + g_00933aa0 * s0);
		view->mVtxCoord((radius - g_007aa120) * c0, (radius - g_007aa120) * s0, 0.0f);

		view->mVtxTexCoord(g_00933b00[frame][0] - g_00933aa4 * c0, g_00933b00[frame][1] + g_00933aa4 * s0);
		view->mVtxCoord(-c0 * radius, s0 * radius, 0.0f);
		view->mVtxTexCoord(g_00933b00[frame][0] - g_00933aa4 * c1, g_00933b00[frame][1] + g_00933aa4 * s1);
		view->mVtxCoord(-c1 * radius, s1 * radius, 0.0f);
		view->mVtxTexCoord(g_00933b00[frame][0] - g_00933aa0 * c1, g_00933b00[frame][1] + g_00933aa0 * s1);
		view->mVtxCoord(-c1 * (radius - g_007aa120), (radius - g_007aa120) * s1, 0.0f);
		view->mVtxTexCoord(g_00933b00[frame][0] - g_00933aa0 * c0, g_00933b00[frame][1] + g_00933aa0 * s0);
		view->mVtxCoord(-c0 * (radius - g_007aa120), (radius - g_007aa120) * s0, 0.0f);

		view->mVtxTexCoord(g_00933b00[frame][0] - g_00933aa4 * c0, g_00933b00[frame][1] + g_00933aa4 * s0);
		view->mVtxCoord(-c0 * radius, -s0 * radius, 0.0f);
		view->mVtxTexCoord(g_00933b00[frame][0] - g_00933aa4 * c1, g_00933b00[frame][1] + g_00933aa4 * s1);
		view->mVtxCoord(-c1 * radius, -s1 * radius, 0.0f);
		view->mVtxTexCoord(g_00933b00[frame][0] - g_00933aa0 * c1, g_00933b00[frame][1] + g_00933aa0 * s1);
		view->mVtxCoord(-c1 * (radius - g_007aa120), -s1 * (radius - g_007aa120), 0.0f);
		view->mVtxTexCoord(g_00933b00[frame][0] - g_00933aa0 * c0, g_00933b00[frame][1] + g_00933aa0 * s0);
		view->mVtxCoord(-c0 * (radius - g_007aa120), -s0 * (radius - g_007aa120), 0.0f);

		view->mVtxTexCoord(g_00933b00[frame][0] - g_00933aa4 * c0, g_00933b00[frame][1] + g_00933aa4 * s0);
		view->mVtxCoord(c0 * radius, -s0 * radius, 0.0f);
		view->mVtxTexCoord(g_00933b00[frame][0] - g_00933aa4 * c1, g_00933b00[frame][1] + g_00933aa4 * s1);
		view->mVtxCoord(c1 * radius, -s1 * radius, 0.0f);
		view->mVtxTexCoord(g_00933b00[frame][0] - g_00933aa0 * c1, g_00933b00[frame][1] + g_00933aa0 * s1);
		view->mVtxCoord((radius - g_007aa120) * c1, -s1 * (radius - g_007aa120), 0.0f);
		view->mVtxTexCoord(g_00933b00[frame][0] - g_00933aa0 * c0, g_00933b00[frame][1] + g_00933aa0 * s0);
		view->mVtxCoord((radius - g_007aa120) * c0, -s0 * (radius - g_007aa120), 0.0f);
	}
	view->mEndPrimitive();
	view->mEnableGlobalBlend(blend);
	view->mSetCullMode(cull);
	view->mSetShadeMode(shade);
	view->mSetCameraMtx(camera);
}
