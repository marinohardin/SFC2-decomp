// Unit:      unsorted/tFx_HellboreBlast.cpp
// Functions: 0x004f77fe to 0x004f7d32, 9 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tFx_HellboreBlast.h"
#include "unsorted/tApp3dBase.h"
#include "unsorted/tEntityMgr.h"
#include <math.h>

extern "C" double fn_00737fa4(double);	// HYPOTHESIS: the C library's cos

extern tEntityMgr g_008e1060;
extern float g_0092f61c;	// HYPOTHESIS: the effects' clock
extern tMatrix gMatrix_0092f5b8;
extern int g_0092f60c;	// a texture id (the view's mPrimitiveTexID takes it)
// HYPOTHESIS: sets of texture coordinates, one for each frame; frames 0 to 10 are used.
extern float g_009347a8[][4];
extern const float g_007aa4b8;	// 5.0f, half the width of the blast's quad at size 1

// HYPOTHESIS: the two points are a place and a direction.
void fn_004f6fe9(const tMatrix &camera, tView3D *view, tPoint3 position, tPoint3 direction);
void fn_004f7fee(float *angle);	// unsorted/fn_004F7FEE.cpp: wraps an angle into a turn

void fn_004f77f6();	// unsorted/fn_004F7000.cpp

// FUNCTION: STARFLEETOP 0x004f77fe
tFx_HellboreBlast::tFx_HellboreBlast(float a, long id, tPoint3 position, float size)
{
	fn_004f77f6();
	field_20 = a;
	field_24 = g_0092f61c;
	field_28 = tPoint3(0.0f, 0.0f, 0.0f);
	field_54 = id;
	field_40 = 0.0f;
	field_44 = 10.0f;
	field_48 = position;
	field_2c8 = true;
	tEntity *target = (tEntity *)g_008e1060.fn_0042496f(field_54);
	if (target)
		field_44 = target->vfunction14();
	field_44 += size;
}

// FUNCTION: STARFLEETOP 0x004f78bb
void tFx_HellboreBlast::vfunction11()
{
	field_2c8 = false;
}

// FUNCTION: STARFLEETOP 0x004f78c3
bool tFx_HellboreBlast::vfunction9()
{
	return field_2c8;
}

// FUNCTION: STARFLEETOP 0x004f78ca ??_GtFx_HellboreBlast@@UAEPAXI@Z

// The implicit destructor, which the compiler emits in this unit: a claim by symbol, with no body.
// FUNCTION: STARFLEETOP 0x004f78e6 ??1tFx_HellboreBlast@@UAE@XZ

// FUNCTION: STARFLEETOP 0x004f7925
void tFx_HellboreBlast::vfunction12(const tPoint3 &p, const tPoint3 &p2, float a)
{
	vfunction5();
	field_28 = p;
	field_34 = p2;
	field_40 = a;
	tPoint3 line = field_28 - field_34;
	float length = line.mLength();
	field_10 = length > field_44 ? length : field_44;
}

// FUNCTION: STARFLEETOP 0x004f798e
void tFx_HellboreBlast::fn_004f798e(tView3D *view, float angle, float t)
{
	float radius = fn_00737fa4(t * kPi) * field_44;
	float offset = t * field_44 * 2;

	tMatrix matrix;
	matrix.mIdentity();
	matrix.mRotZRadians(angle);
	matrix.mTranslate(field_44 - offset, 0.0f, 0.0f);
	matrix.mPostTranslate(field_34.x, field_34.y, field_34.z);

	tMatrix centre;
	centre.mIdentity();
	centre.mForceTranslate(field_34.x, field_34.y, field_34.z);

	for (int i = 0; i < 12; i++)
	{
		double a = i * (1.0f / 12) * kPi * 2;
		float s = sin(a);
		float c = fn_00737fa4(a);
		tPoint3 position(0.0f, s * radius, c * radius);
		double b = t * kPi;
		float s2 = sin(b);
		tPoint3 direction(-fn_00737fa4(b), s2 * s, s2 * c);
		tPoint3 end = position + direction;
		matrix.mTransform(position);
		matrix.mTransform(end);
		direction = end - position;
		view->mPrimitiveTexID(g_0092f60c);
		fn_004f6fe9(gMatrix_0092f5b8, view, position, direction);
	}
}

// FUNCTION: STARFLEETOP 0x004f7b83
void tFx_HellboreBlast::fn_004f7b83(tView3D *view, float t, tPoint3 position, float size)
{
	int frame = (int)(t < 1.0f ? t * 11.0f : 10.0f);
	gMatrix_0092f5b8.mTransform(position);
	view->mPrimitiveTexID(g_0092f60c);
	view->mVtxColor(1.0f, 1.0f, 1.0f);
	view->mBeginPrimitive((ePrimitiveType)7);
	view->mVtxTexCoord(g_009347a8[frame][0], g_009347a8[frame][1]);
	view->mVtxCoord(position.x - g_007aa4b8 * size, position.y - g_007aa4b8 * size, position.z);
	view->mVtxTexCoord(g_009347a8[frame][2], g_009347a8[frame][1]);
	view->mVtxCoord(position.x + g_007aa4b8 * size, position.y - g_007aa4b8 * size, position.z);
	view->mVtxTexCoord(g_009347a8[frame][2], g_009347a8[frame][3]);
	view->mVtxCoord(position.x + g_007aa4b8 * size, position.y + g_007aa4b8 * size, position.z);
	view->mVtxTexCoord(g_009347a8[frame][0], g_009347a8[frame][3]);
	view->mVtxCoord(position.x - g_007aa4b8 * size, position.y + g_007aa4b8 * size, position.z);
	view->mEndPrimitive();
}

#include "unsorted/tEntityMgr.h"
#include "unsorted/tEntityShip.h"

extern tEntityMgr g_008e1060;
extern float g_0092f61c;	// HYPOTHESIS: the effects' clock
extern tMatrix gMatrix_009346d0;
extern const float g_007aa4b0;	// 0.25f, the part of the blast's life each flash takes
// HYPOTHESIS: set up at startup from the constants: the scale from the blast's life to a flash's,
// the part of the life the ring takes, and the scale from the blast's life to the ring's.
extern float g_009346c0;
extern float g_009346bc;
extern float g_009346b8;

// FUNCTION: STARFLEETOP 0x004f7d32
void tFx_HellboreBlast::vfunction2(void *a)
{
	tView3D *view = (tView3D *)a;
	if (!vfunction6() || !field_2c8)
		return;

	unsigned char blend = view->mEnableGlobalBlend(1);
	unsigned int shade = view->mSetShadeMode(5);
	unsigned int cull = view->mSetCullMode(0);
	unsigned char lighting = view->mEnableLighting(1);

	float t = g_0092f61c - field_24;
	t = (t < field_20 ? t : field_20) / field_20;

	view->mSetCameraMtx(gMatrix_009346d0);
	view->mSetModelMtx(gMatrix_009346d0);

	tPoint3 from = field_28 - field_34;
	float fromAngle = from.x != 0.0f ? atan2(from.y, from.x) : kPi * 0.5;
	float part;
	if (t < g_007aa4b0)
	{
		part = g_009346c0 * t;
		fn_004f7b83(view, part, field_28, part * 1.5f);
	}

	tPhysicalEntity *target = (tPhysicalEntity *)g_008e1060.fn_0042496f(field_54);
	if (target)
	{
		tPoint3 to = target->vfunction29(field_48, false) - field_34;
		float toAngle = (to.x != 0.0f ? atan2(to.y, to.x) : kPi * 0.5) + kPi;
		if (1.0f - g_007aa4b0 < t)
		{
			part = (t - 1.0f + g_007aa4b0) * g_009346c0;
			fn_004f7b83(view, part, field_34 + to, part * 2.5f);
		}
		if (t < g_009346bc)
		{
			part = g_009346b8 * t;
			fn_004f7fee(&fromAngle);
			fn_004f7fee(&toAngle);
			// The original turns the long way round: it wraps the angles that need no wrap.
			if (fabs(toAngle - fromAngle) > kPi)
				fn_004f798e(view, (toAngle - fromAngle) * part + fromAngle, part);
			else if (fromAngle > toAngle)
				fn_004f798e(view, (toAngle - fromAngle + kPi * 2) * part + fromAngle, part);
			else
				fn_004f798e(view, (toAngle - fromAngle - kPi * 2) * part + fromAngle, part);
		}
	}

	view->mEnableLighting(lighting);
	view->mEnableGlobalBlend(blend);
	view->mSetCullMode(cull);
	view->mSetShadeMode(shade);
	view->mSetCameraMtx(gMatrix_0092f5b8);
}
