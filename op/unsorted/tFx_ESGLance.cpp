//	tFx_ESGLance.cpp: tFx_ESGLance, the effect of an ESG lance.
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)

#include "unsorted/tFx_ESGLance.h"
#include "unsorted/fn_008cc620_object.h"
#include "unsorted/tApp3dBase.h"

extern long g_00934068;
extern bool g_009340d8;
extern float g_0092f61c;	// HYPOTHESIS: the effects' clock

float fn_004baeb1(float x);

#include <stdlib.h>
#include "Tiger/tvectormath.h"

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global; 0x004bd431 is its destructor wrapper.
// FUNCTION: STARFLEETOP 0x004f2363
void fn_004f2363()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: a matrix that starts as identity; no unit reads it by name yet.
// FUNCTION: STARFLEETOP 0x004f2374
tMatrix g_00934070;

// MATCH-ONLY: the initial value is a macro because the manifest tool reads a global's definition
// only when its line holds no brace or parenthesis.
#define g_009340b8_VALUE { \
	{ fn_004baeb1( 0.0f ), fn_004baeb1( 255.0f ) }, \
	{ fn_004baeb1( 64.0f ), fn_004baeb1( 255.0f ) }, \
	{ fn_004baeb1( 128.0f ), fn_004baeb1( 255.0f ) }, \
	{ fn_004baeb1( 192.0f ), fn_004baeb1( 255.0f ) } }
// HYPOTHESIS: the texture corners of the four frames (0x20 bytes, up to g_009340d8).
// FUNCTION: STARFLEETOP 0x004f238b
tPoint2 g_009340b8[4] = g_009340b8_VALUE;

// FUNCTION: STARFLEETOP 0x004f242a
tFx_ESGLance::tFx_ESGLance()
{
	field_38 = 0.0f;
	field_3c = 0;
	if (!g_009340d8)
	{
		g_00934068 = g_008cc620->vfunction2( "assets/textures/lance3.bmp", 1, 0, 0 );
		g_009340d8 = 1;
	}
}

// FUNCTION: STARFLEETOP 0x004f248a
void tFx_ESGLance::fn_004f248a()
{
	const float frames = 4.0f;
	float t = g_0092f61c * frames;
	t -= (int)t;
	field_3c = (int)(frames - (t < 1.0f ? t * frames : 3.0f));
	if (field_3c > 3)
	{
		field_3c = 0;
	}
}

// FUNCTION: STARFLEETOP 0x004f24df
float tFx_ESGLance::fn_004f24df(float a)
{
	if (field_38 >= 0.165)
	{
		return a;
	}
	float t = field_38 * 6.0606060606060606;
	return t * t * t * a;
}

// FUNCTION: STARFLEETOP 0x004f250b
void tFx_ESGLance::fn_004f250b(tView3D *view)
{
	tPoint3 dir = field_2c - field_20;
	float length = dir.mLength();
	float reach = fn_004f24df(length);
	if (length != 0.0f)
	{
		dir *= 1.0f / length;
		static tPoint3 up(0.0f, 0.0f, 1.0f);
		tPoint3 side = up % dir;

		tMatrix matrix;
		tMtx4x4 &m = matrix.mGetMtx4x4();
		m[0][0] = dir.x;	m[0][1] = side.x;	m[0][2] = up.x;	m[0][3] = field_20.x;
		m[1][0] = dir.y;	m[1][1] = side.y;	m[1][2] = up.y;	m[1][3] = field_20.y;
		m[2][0] = dir.z;	m[2][1] = side.z;	m[2][2] = up.z;	m[2][3] = field_20.z;
		m[3][0] = 0.0f;	m[3][1] = 0.0f;	m[3][2] = 0.0f;	m[3][3] = 1.0f;
		view->mSetModelMtx(matrix);

		if (view->mGetCaps() & 0x20)
		{
			view->mPrimitiveTexID(g_00934068);
		}
		else
		{
			view->mPrimitiveTexID(0);
		}
		if (view->mBeginPrimitive((ePrimitiveType)7))
		{
			float du = fn_004baeb1(64.0f);
			float dv = fn_004baeb1(255.0f);
			float u = g_009340b8[field_3c].u;
			float v = g_009340b8[field_3c].v;

			view->mVtxColor(1.0f, 1.0f, 1.0f);
			view->mVtxTexCoord(u, v);
			view->mVtxCoord(0.0f, 1.0f, 0.0f);
			float u2 = u + du;
			view->mVtxTexCoord(u2, v);
			view->mVtxCoord(0.0f, -1.0f, 0.0f);
			view->mVtxColor(1.0f, 1.0f, 1.0f);
			float v2 = v + dv;
			view->mVtxTexCoord(u2, v2);
			view->mVtxCoord(reach, -1.0f, 0.0f);
			view->mVtxTexCoord(u, v2);
			view->mVtxCoord(reach, 1.0f, 0.0f);

			view->mVtxColor(1.0f, 1.0f, 1.0f);
			view->mVtxTexCoord(u, v);
			view->mVtxCoord(0.0f, 0.0f, 1.0f);
			view->mVtxTexCoord(u2, v);
			view->mVtxCoord(0.0f, 0.0f, -1.0f);
			view->mVtxColor(1.0f, 1.0f, 1.0f);
			view->mVtxTexCoord(u2, v2);
			view->mVtxCoord(reach, 0.0f, -1.0f);
			view->mVtxTexCoord(u, v2);
			view->mVtxCoord(reach, 0.0f, 1.0f);
			view->mEndPrimitive();
			fn_004f248a();
		}
	}
}

// The exit destructor of `up`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004f28e2 _$E8

// FUNCTION: STARFLEETOP 0x004f28e3
void tFx_ESGLance::vfunction2(void *a)
{
	tView3D *view = (tView3D *)a;	// HYPOTHESIS: the argument is the 3D view (the slots called are tView3D's)

	if (vfunction6())
	{
		unsigned char blend = view->mEnableGlobalBlend(1);
		unsigned int shade = view->mSetShadeMode(3);
		unsigned int cull = view->mSetCullMode(0);
		fn_004f250b(view);
		view->mEnableGlobalBlend(blend);
		view->mSetCullMode(cull);
		view->mSetShadeMode(shade);
	}
}
