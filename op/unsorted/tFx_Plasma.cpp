// Unit:      unsorted/tFx_Plasma.cpp
// Functions: 0x00501bd3 to 0x00502326, 10 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#define tvectormath_spark_members
#include "Tiger/tvectormath.h"
#include "unsorted/tFx_Base.h"
#include "unsorted/fn_0069B000.h"
#include "unsorted/tApp3dBase.h"
#include <math.h>

extern double g_0090bef0;
extern const float g_007aa92c;	// 0.6f, half the width of a point's quad at scale 1
extern const float g_007aa930;	// 0.0425f, the life of a point
extern float g_007aa934;	// 6.0f, the points launched for each unit of distance
extern const float g_007aa938;	// 15.0f, the speed of a point
extern float g_007aa93c;	// 2.0f
extern float g_0092f61c;
extern long g_00966acc;	// the first of seven texture ids, one for each kind of plasma
extern tMatrix gMatrix_0092f5b8;
extern tMatrix gMatrix_00966af0;
// HYPOTHESIS: 32 sets of texture coordinates, one for each frame.
extern float g_00966b38[32][4];
extern float g_00966ae8;	// the part of a point's life in which it brightens
// HYPOTHESIS: 4 sets of texture coordinates, one for each frame of a point.
extern float g_00966d38[4][4];

void fn_00501b0e();

// HYPOTHESIS: the argument is the kind of plasma that field_3c holds, typed as the table has it.
// FUNCTION: STARFLEETOP 0x00501bd3
tFx_Plasma::tFx_Plasma( tBmpSurf *bmp )
	: field_3c((long)bmp), field_1f94(false)
{
	field_0e = 1;
	fn_00501b0e();
	field_40 = true;
}

// FUNCTION: STARFLEETOP 0x00501c2e
void tFx_Plasma::vfunction11()
{
	field_40 = false;
}

// FUNCTION: STARFLEETOP 0x00501c33
bool tFx_Plasma::vfunction9()
{
	return field_40;
}

// FUNCTION: STARFLEETOP 0x00501c37
// FUNCTION: STARFLEETOP 0x00501c53
tFx_Plasma::~tFx_Plasma()
{
}

// FUNCTION: STARFLEETOP 0x00501c5e
void tFx_Plasma::vfunction16()
{
	if (!field_1f94)
	{
		field_1f94 = true;
		field_1f88 = field_20;
		field_1f98 = 0;
	}

	tPoint3 moved = field_20 - field_1f88;
	float length = moved.mLength();
	int count = (int) (length * g_007aa934);
	float scale = 1.0f - field_38;
	for (int i = 0; field_1f98 < count && i < 200; i++)
	{
		if (!field_48[i].m_20)
		{
			field_48[i].m_0c = tPoint3(frand() * 2.0f - 1.0f, frand() * 2.0f - 1.0f, frand() * 2.0f - 1.0f);
			field_48[i].m_00 = field_20 + field_48[i].m_0c * 1.6f * scale * 0.5f;
			double now = g_0090bef0;
			field_48[i].m_18 = now;
			field_48[i].m_0c *= g_007aa938;
			field_48[i].m_20 = true;
			field_1f98++;
		}
	}
}

// FUNCTION: STARFLEETOP 0x00501dcd
tPoint3 fn_00501dcd_Object::fn_00501dcd() const
{
	// MATCH-ONLY: the subtraction in two steps keeps the original's instruction order.
	double t = g_0090bef0;
	t -= m_18;
	return m_00 + m_0c * (float) t;
}

// FUNCTION: STARFLEETOP 0x00501e02
void fn_00501dcd_Object::fn_00501e02(tView3D *view, int frame, float scale, long type)
{
	if (!m_20)
		return;

	float age = g_0090bef0 - m_18;
	if (age > g_007aa930)
	{
		m_20 = false;
		return;
	}

	tPoint3 pos = fn_00501dcd();
	gMatrix_0092f5b8.mTransform(pos);

	float shade = (age > g_00966ae8 ? 1.0f - (age - g_00966ae8) / (g_007aa930 - g_00966ae8) : age / g_00966ae8) * scale;
	float size = g_007aa92c * scale;
	view->mPrimitiveTexID((&g_00966acc)[type]);
	view->mVtxColor(shade, shade, shade);
	view->mBeginPrimitive((ePrimitiveType) 7);
	view->mVtxTexCoord(g_00966d38[frame][0], g_00966d38[frame][1]);
	view->mVtxCoord(pos.x - size, pos.y - size, pos.z);
	view->mVtxTexCoord(g_00966d38[frame][2], g_00966d38[frame][1]);
	view->mVtxCoord(pos.x + size, pos.y - size, pos.z);
	view->mVtxTexCoord(g_00966d38[frame][2], g_00966d38[frame][3]);
	view->mVtxCoord(pos.x + size, pos.y + size, pos.z);
	view->mVtxTexCoord(g_00966d38[frame][0], g_00966d38[frame][3]);
	view->mVtxCoord(pos.x - size, pos.y + size, pos.z);
	view->mEndPrimitive();
}

// FUNCTION: STARFLEETOP 0x00501fed
void tFx_Plasma::vfunction2(void *a)
{
	tView3D *view = (tView3D *)a;	// HYPOTHESIS: the argument is the 3D view (the slots called are tView3D's)

	if (vfunction6())
	{
		view->mSetCameraMtx(gMatrix_00966af0);
		view->mSetModelMtx(gMatrix_00966af0);
		unsigned char blend = view->mEnableGlobalBlend(1);
		unsigned int cull = view->mSetCullMode(0);
		unsigned int shade = view->mSetShadeMode(3);

		if (field_40)
		{
			vfunction16();

			tPoint3 pos = field_20;
			gMatrix_0092f5b8.mTransform(pos);

			float t = g_0092f61c * 2.0f;
			t -= (int) t;
			int frame = (int) (t < 1.0f ? t * 32.0f : 31.0f);

			float spin = g_0092f61c * 0.05f;
			tMatrix model;
			model.mIdentity();
			model.mRotZRadians((spin - (int) spin) * kPi * 2.0);
			model.mPostTranslate(pos.x, pos.y, pos.z);
			view->mSetModelMtx(model);

			float scale = 1.0f - field_38;
			float size = scale * 1.6f;
			view->mPrimitiveTexID((&g_00966acc)[field_3c]);
			view->mVtxColor(scale, scale, scale);
			view->mBeginPrimitive((ePrimitiveType) 7);
			view->mVtxTexCoord(g_00966b38[frame][0], g_00966b38[frame][1]);
			view->mVtxCoord(-size, -size, 0.0f);
			view->mVtxTexCoord(g_00966b38[frame][2], g_00966b38[frame][1]);
			view->mVtxCoord(size, -size, 0.0f);
			view->mVtxTexCoord(g_00966b38[frame][2], g_00966b38[frame][3]);
			view->mVtxCoord(size, size, 0.0f);
			view->mVtxTexCoord(g_00966b38[frame][0], g_00966b38[frame][3]);
			view->mVtxCoord(-size, size, 0.0f);
			view->mEndPrimitive();
		}

		view->mSetModelMtx(gMatrix_00966af0);

		float t = g_0092f61c * 5.0f;
		t -= (int) t;
		int frame = (int) (t < 1.0f ? t * 4.0f : 3.0f);
		for (int i = 0; i < 200; i++)
		{
			if (field_48[i].m_20)
				field_48[i].fn_00501e02(view, frame, 1.0f - field_38, field_3c);
		}

		view->mSetShadeMode(shade);
		view->mSetCullMode(cull);
		view->mEnableGlobalBlend(blend);
		view->mSetCameraMtx(gMatrix_0092f5b8);
	}
}

// FUNCTION: STARFLEETOP 0x00502326
void tFx_Plasma::vfunction13()
{
	int count = 1;
	int i;

	field_14 = field_20;
	for (i = 0; i < 200; i++)
	{
		if (field_48[i].m_20)
		{
			field_14 += field_48[i].fn_00501dcd();
			count++;
		}
	}
	field_14 /= (float) count;

	field_10 = g_007aa93c;
	for (i = 0; i < 200; i++)
	{
		if (field_48[i].m_20)
		{
			tPoint3 d = field_48[i].fn_00501dcd() - field_14;
			float r = d * d;
			if (field_10 < r)
				field_10 = r;
		}
	}
	field_10 = (float) sqrt(field_10);
}
