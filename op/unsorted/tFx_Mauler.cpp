// Unit:      unsorted/tFx_Mauler.cpp
// Functions: 0x004fcc33 to 0x004fd2d0, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include <stdlib.h>

#include "unsorted/tFx_Mauler.h"
#include "unsorted/tFx_ESGLance.h"
#include "unsorted/tApp3dBase.h"
#include "unsorted/fn_008cc620_object.h"

extern char g_00946294;
extern long g_00946248;	// HYPOTHESIS: the beam's texture handle

float fn_004baeb1(float x);
void fn_004bd431();	// the empty exit destructor

static const float kFloatToInt = 12582912.0f;	// 0x007aa6a8

// HYPOTHESIS: the atexit registration of a global whose initializer (not listed) jumps here.
// FUNCTION: STARFLEETOP 0x004fcc10
void fn_004fcc10()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: a matrix that starts as identity; no unit reads it by name yet.
// FUNCTION: STARFLEETOP 0x004fcc21
tMatrix g_00946250;

// FUNCTION: STARFLEETOP 0x004fcc33
tFx_Mauler::tFx_Mauler()
{
	field_38 = 0.0f;
	if (!g_00946294)
	{
		g_00946248 = g_008cc620->vfunction2("assets/textures/fx_mauler_beam.bmp", 1, 0, 0);
		g_00946294 = 1;
	}
}

// FUNCTION: STARFLEETOP 0x004fcc90
void tFx_Mauler::fn_004fcc90(class tView3D *view)
{
	tPoint3 dir = field_2c - field_20;
	float length = dir.mLength();
	float reach = ((tFx_ESGLance *)this)->fn_004f24df(length);	// HYPOTHESIS: the two classes lay out the same members up to +0x3c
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
		// The sum's low 16 bits are the integer part: 12582912 is 1.5 * 2^23.
		float round = field_38 * 262144.0f;
		round += kFloatToInt;
		matrix.mRotX(*(tAngle *)&round);
		view->mSetModelMtx(matrix);

		if (view->mGetCaps() & 0x20)
		{
			view->mPrimitiveTexID(g_00946248);
		}
		else
		{
			view->mPrimitiveTexID(0);
		}
		if (view->mBeginPrimitive((ePrimitiveType)7))
		{
			float u = fn_004baeb1(160.0f);
			float v = fn_004baeb1(64.0f);

			view->mVtxColor(0.29f, 0.6f, 0.65f);
			view->mVtxTexCoord(u, v);
			view->mVtxCoord(0.0f, 5.0f, 0.0f);
			float u2 = u + 0.125f;
			view->mVtxTexCoord(u2, v);
			view->mVtxCoord(0.0f, -5.0f, 0.0f);
			view->mVtxColor(0.29f, 0.6f, 0.65f);
			float v2 = v + 0.25f;
			view->mVtxTexCoord(u2, v2);
			view->mVtxCoord(reach, -5.0f, 0.0f);
			view->mVtxTexCoord(u, v2);
			view->mVtxCoord(reach, 5.0f, 0.0f);

			view->mVtxColor(0.29f, 0.6f, 0.65f);
			view->mVtxTexCoord(u, v);
			view->mVtxCoord(0.0f, 0.0f, 5.0f);
			view->mVtxTexCoord(u2, v);
			view->mVtxCoord(0.0f, 0.0f, -5.0f);
			view->mVtxColor(0.29f, 0.6f, 0.65f);
			view->mVtxTexCoord(u2, v2);
			view->mVtxCoord(reach, 0.0f, -5.0f);
			view->mVtxTexCoord(u, v2);
			view->mVtxCoord(reach, 0.0f, 5.0f);

			view->mVtxColor(1.0f, 1.0f, 1.0f);
			view->mVtxTexCoord(u, v);
			view->mVtxCoord(0.0f, 1.0f, 0.0f);
			view->mVtxTexCoord(u2, v);
			view->mVtxCoord(0.0f, -1.0f, 0.0f);
			view->mVtxColor(1.0f, 1.0f, 1.0f);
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
		}
	}
}

// The exit destructor of `up`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004fd2cf _$E5

// FUNCTION: STARFLEETOP 0x004fd2d0
void tFx_Mauler::vfunction2(void *a)
{
	tView3D *view = (tView3D *)a;	// HYPOTHESIS: the argument is the 3D view (the slots called are tView3D's)

	if (vfunction6())
	{
		unsigned char blend = view->mEnableGlobalBlend(1);
		unsigned int shade = view->mSetShadeMode(3);
		unsigned int cull = view->mSetCullMode(0);
		fn_004fcc90(view);
		view->mEnableGlobalBlend(blend);
		view->mSetCullMode(cull);
		view->mSetShadeMode(shade);
	}
}
