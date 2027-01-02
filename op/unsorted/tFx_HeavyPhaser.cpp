// Unit:      unsorted/tFx_HeavyPhaser.cpp
// Functions: 0x004f5525 to 0x004f5baa, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tFx_Base.h"
#include "unsorted/tApp3dBase.h"

#include "unsorted/tFx_HeavyPhaser.h"
#include "unsorted/tFx_ESGLance.h"
#include <stdlib.h>

extern int gObject_0092f600;

float fn_004baeb1(float x);

static const float kFloatToInt = 12582912.0f;	// 0x007aa3e8

// The destructor the atexit stubs of the library's statics register: it only returns.
void fn_004bd431();

// HYPOTHESIS: the atexit registration of std::ctype<unsigned short>::id (its guard is at
// 0x00c8193c); the harness cannot claim the library's own copy, which has source lines.
// FUNCTION: STARFLEETOP 0x004f5502
void fn_004f5502()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: a global matrix at 0x00934530; its name is not known.
// FUNCTION: STARFLEETOP 0x004f5513
tMatrix g_00934530;

// FUNCTION: STARFLEETOP 0x004f5525
tFx_HeavyPhaser::tFx_HeavyPhaser(const tPoint3 &p, const tPoint3 &p2)
{
	field_3c = p;
	field_48 = p2;
	field_38 = 0.0f;
}

// FUNCTION: STARFLEETOP 0x004f5568
void tFx_HeavyPhaser::fn_004f5568(tView3D *view)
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
		float round = field_38 * 65536.0f;
		round += kFloatToInt;
		matrix.mRotX(*(tAngle *)&round);
		view->mSetModelMtx(matrix);

		if (view->mGetCaps() & 0x20)
		{
			view->mPrimitiveTexID(gObject_0092f600);
		}
		else
		{
			view->mPrimitiveTexID(0);
		}
		if (view->mBeginPrimitive((ePrimitiveType)7))
		{
			float u = fn_004baeb1(160.0f);
			float v = fn_004baeb1(64.0f);

			view->mVtxColor(field_3c.x, field_3c.y, field_3c.z);
			view->mVtxTexCoord(u, v);
			view->mVtxCoord(0.0f, 0.18f, 0.0f);
			float u2 = u + 0.125f;
			view->mVtxTexCoord(u2, v);
			view->mVtxCoord(0.0f, -0.18f, 0.0f);
			view->mVtxColor(field_48.x, field_48.y, field_48.z);
			float v2 = v + 0.25f;
			view->mVtxTexCoord(u2, v2);
			view->mVtxCoord(reach, -0.18f, 0.0f);
			view->mVtxTexCoord(u, v2);
			view->mVtxCoord(reach, 0.18f, 0.0f);

			view->mVtxColor(field_3c.x, field_3c.y, field_3c.z);
			view->mVtxTexCoord(u, v);
			view->mVtxCoord(0.0f, 0.0f, 0.18f);
			view->mVtxTexCoord(u2, v);
			view->mVtxCoord(0.0f, 0.0f, -0.18f);
			view->mVtxColor(field_48.x, field_48.y, field_48.z);
			view->mVtxTexCoord(u2, v2);
			view->mVtxCoord(reach, 0.0f, -0.18f);
			view->mVtxTexCoord(u, v2);
			view->mVtxCoord(reach, 0.0f, 0.18f);
			view->mEndPrimitive();

			view->mVtxColor(field_48.x, field_48.y, field_3c.z);
			view->mVtxTexCoord(u, v);
			view->mVtxCoord(0.0f, 0.3f, 0.0f);
			view->mVtxTexCoord(u2, v);
			view->mVtxCoord(0.0f, -0.3f, 0.0f);
			view->mVtxColor(field_48.x, field_48.y, field_48.z);
			view->mVtxTexCoord(u2, v2);
			view->mVtxCoord(reach, -0.3f, 0.0f);
			view->mVtxTexCoord(u, v2);
			view->mVtxCoord(reach, 0.3f, 0.0f);

			view->mVtxColor(field_48.x, field_48.y, field_3c.z);
			view->mVtxTexCoord(u, v);
			view->mVtxCoord(0.0f, 0.0f, 0.3f);
			view->mVtxTexCoord(u2, v);
			view->mVtxCoord(0.0f, 0.0f, -0.3f);
			view->mVtxColor(field_48.x, field_48.y, field_48.z);
			view->mVtxTexCoord(u2, v2);
			view->mVtxCoord(reach, 0.0f, -0.3f);
			view->mVtxTexCoord(u, v2);
			view->mVtxCoord(reach, 0.0f, 0.3f);
			view->mEndPrimitive();
		}
	}
}

// The exit destructor of `up`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004f5ba9 _$E5

// FUNCTION: STARFLEETOP 0x004f5baa
void tFx_HeavyPhaser::vfunction2(void *a)
{
	tView3D *view = (tView3D *)a;	// HYPOTHESIS: the argument is the 3D view (the slots called are tView3D's)

	if (vfunction6())
	{
		unsigned char blend = view->mEnableGlobalBlend(1);
		unsigned int shade = view->mSetShadeMode(3);
		unsigned int cull = view->mSetCullMode(0);
		fn_004f5568(view);
		view->mEnableGlobalBlend(blend);
		view->mSetCullMode(cull);
		view->mSetShadeMode(shade);
	}
}
