// Unit:      unsorted/tFx_Phaser.cpp
// Functions: 0x004ffe06 to 0x00500312, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include <stdlib.h>

#include "unsorted/tFx_Phaser.h"
#include "unsorted/tApp3dBase.h"
#include "unsorted/tFx_ESGLance.h"
#include "unsorted/fn_0069B000.h"

extern int gObject_0092f600;

float fn_004baeb1(float x);

static const float kFloatToInt = 12582912.0f;	// 0x007aa878

#include <stdlib.h>
#include "Tiger/tvectormath.h"

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global; 0x004bd431 is its destructor wrapper.
// FUNCTION: STARFLEETOP 0x004ffde3
void fn_004ffde3()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: a matrix that starts as identity; no unit reads it by name yet.
// FUNCTION: STARFLEETOP 0x004ffdf4
tMatrix g_00966950;

// FUNCTION: STARFLEETOP 0x004ffe06
tFx_Phaser::tFx_Phaser( tBmpSurf *bmp )
{
	field_40 = *(tPoint3 *)bmp;
	field_38 = 0.0f;
	field_3c = 1.0f;
}

// FUNCTION: STARFLEETOP 0x004ffe39
void tFx_Phaser::fn_004ffe39(tView3D *view)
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

		// The brightness wanders at random between 0.6 and 1.
		float step = 1.0 - frand() * 2.0f;
		field_3c += step * 0.2f;
		field_3c = __max(0.6f, __min(1.0f, field_3c));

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

			float fade = 1.0f - field_38;
			tPoint3 colour;
			colour.x = field_40.x * field_3c * fade;
			colour.y = field_40.y * field_3c * fade;
			colour.z = field_40.z * field_3c * fade;
			tPoint3 dim;
			dim.x = colour.x - 0.5f;
			if (dim.x < 0.0f)
			{
				dim.x = 0.0f;
			}
			dim.y = colour.y - 0.5f;
			if (dim.y < 0.0f)
			{
				dim.y = 0.0f;
			}
			dim.z = colour.z - 0.5f;
			if (dim.z < 0.0f)
			{
				dim.z = 0.0f;
			}

			view->mVtxColor(dim.x, dim.y, dim.z);
			view->mVtxTexCoord(u, v);
			view->mVtxCoord(0.0f, 0.15f, 0.0f);
			float u2 = u + 0.125f;
			view->mVtxTexCoord(u2, v);
			view->mVtxCoord(0.0f, -0.15f, 0.0f);
			view->mVtxColor(colour.x, colour.y, colour.z);
			float v2 = v + 0.25f;
			view->mVtxTexCoord(u2, v2);
			view->mVtxCoord(reach, -0.15f, 0.0f);
			view->mVtxTexCoord(u, v2);
			view->mVtxCoord(reach, 0.15f, 0.0f);

			view->mVtxColor(dim.x, dim.y, dim.z);
			view->mVtxTexCoord(u, v);
			view->mVtxCoord(0.0f, 0.0f, 0.15f);
			view->mVtxTexCoord(u2, v);
			view->mVtxCoord(0.0f, 0.0f, -0.15f);
			view->mVtxColor(colour.x, colour.y, colour.z);
			view->mVtxTexCoord(u2, v2);
			view->mVtxCoord(reach, 0.0f, -0.15f);
			view->mVtxTexCoord(u, v2);
			view->mVtxCoord(reach, 0.0f, 0.15f);
			view->mEndPrimitive();
		}
	}
}

// The exit destructor of `up`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x00500305 _$E5

// Passes its own ecx and argument on to the member above.



// FUNCTION: STARFLEETOP 0x00500306
void tFx_Phaser::fn_00500306( tView3D *view )
{
	fn_004ffe39( view );
}

// FUNCTION: STARFLEETOP 0x00500312
void tFx_Phaser::vfunction2(void *a)
{
	tView3D *view = (tView3D *)a;	// HYPOTHESIS: the argument is the 3D view (the slots called are tView3D's)

	if (vfunction6())
	{
		unsigned char blend = view->mEnableGlobalBlend(1);
		unsigned int shade = view->mSetShadeMode(3);
		unsigned int cull = view->mSetCullMode(0);
		fn_00500306(view);



		view->mEnableGlobalBlend(blend);
		view->mSetCullMode(cull);
		view->mSetShadeMode(shade);
	}
}
