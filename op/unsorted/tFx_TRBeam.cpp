//	tFx_TRBeam.cpp: tFx_TRBeam, a beam's effect.
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)

#include <stdlib.h>

#include "unsorted/tFx_TRBeam.h"
#include "unsorted/tFx_ESGLance.h"
#include "unsorted/tApp3dBase.h"

extern int gObject_0092f600;

float fn_004baeb1(float x);

static const float kFloatToInt = 12582912.0f;	// 0x007aacf0

// The class has no destructor of its own; the constructor below emits its vftable.
// FUNCTION: STARFLEETOP 0x004ec3e8 ??1tFx_TRBeam@@UAE@XZ

// FUNCTION: STARFLEETOP 0x004ed97d ??_GtFx_TRBeam@@UAEPAXI@Z

// The destructor the atexit stubs of the library's statics register: it only returns.
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a library static's exit destructor; which static
// is not known.
// FUNCTION: STARFLEETOP 0x005080f2
void fn_005080f2()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: a global matrix at 0x00967a60; its name is not known.
// FUNCTION: STARFLEETOP 0x00508103
tMatrix g_00967a60;

// FUNCTION: STARFLEETOP 0x00508115
tFx_TRBeam::tFx_TRBeam()
{
	field_38 = 0.0f;
	field_3c = 1.0f;
}

// FUNCTION: STARFLEETOP 0x00508131
void tFx_ESGLance::vfunction12(const tPoint3 &p, const tPoint3 &p2, float a)
{
	vfunction5();
	field_20 = p;
	field_2c = p2;
	field_38 = a;
}

// Draws the beam as two crossed quads, then two of half the width and half the brightness.
// FUNCTION: STARFLEETOP 0x0050816e
void tFx_TRBeam::fn_0050816e(class tView3D *view)
{
	tPoint3 dir = field_2c - field_20;
	float length = dir.mLength();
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

			view->mVtxColor(0.0f, 0.0f, 1.0f);
			view->mVtxTexCoord(u, v);
			view->mVtxCoord(0.0f, 0.36f, 0.0f);
			float u2 = u + 0.125f;
			view->mVtxTexCoord(u2, v);
			view->mVtxCoord(0.0f, -0.36f, 0.0f);
			view->mVtxColor(0.0f, 0.0f, 1.0f);
			float v2 = v + 0.25f;
			view->mVtxTexCoord(u2, v2);
			view->mVtxCoord(length, -0.36f, 0.0f);
			view->mVtxTexCoord(u, v2);
			view->mVtxCoord(length, 0.36f, 0.0f);

			view->mVtxColor(0.0f, 0.0f, 1.0f);
			view->mVtxTexCoord(u, v);
			view->mVtxCoord(0.0f, 0.0f, 0.36f);
			view->mVtxTexCoord(u2, v);
			view->mVtxCoord(0.0f, 0.0f, -0.36f);
			view->mVtxColor(0.0f, 0.0f, 1.0f);
			view->mVtxTexCoord(u2, v2);
			view->mVtxCoord(length, 0.0f, -0.36f);
			view->mVtxTexCoord(u, v2);
			view->mVtxCoord(length, 0.0f, 0.36f);

			view->mVtxColor(0.0f, 0.0f, 0.5f);
			view->mVtxTexCoord(u, v);
			view->mVtxCoord(0.0f, 0.18f, 0.0f);
			view->mVtxTexCoord(u2, v);
			view->mVtxCoord(0.0f, -0.18f, 0.0f);
			view->mVtxColor(0.0f, 0.0f, 0.5f);
			view->mVtxTexCoord(u2, v2);
			view->mVtxCoord(length, -0.18f, 0.0f);
			view->mVtxTexCoord(u, v2);
			view->mVtxCoord(length, 0.18f, 0.0f);

			view->mVtxColor(0.0f, 0.0f, 0.5f);
			view->mVtxTexCoord(u, v);
			view->mVtxCoord(0.0f, 0.0f, 0.18f);
			view->mVtxTexCoord(u2, v);
			view->mVtxCoord(0.0f, 0.0f, -0.18f);
			view->mVtxColor(0.0f, 0.0f, 0.5f);
			view->mVtxTexCoord(u2, v2);
			view->mVtxCoord(length, 0.0f, -0.18f);
			view->mVtxTexCoord(u, v2);
			view->mVtxCoord(length, 0.0f, 0.18f);
			view->mEndPrimitive();
		}
	}
}

// The exit destructor of `up`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x0050878c _$E5

// FUNCTION: STARFLEETOP 0x0050878d
void tFx_TRBeam::vfunction2(void *a)
{
	tView3D *view = (tView3D *)a;	// HYPOTHESIS: the argument is the 3D view (the slots called are tView3D's)

	if (vfunction6())
	{
		unsigned char blend = view->mEnableGlobalBlend(1);
		unsigned int shade = view->mSetShadeMode(3);
		unsigned int cull = view->mSetCullMode(0);
		fn_0050816e(view);
		view->mEnableGlobalBlend(blend);
		view->mSetCullMode(cull);
		view->mSetShadeMode(shade);
	}
}
