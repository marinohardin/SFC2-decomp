// Unit:      unsorted/fn_00498000.cpp
// Functions: 0x004983ef to 0x00498ebf, 14 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#define tvectormath_all_members

#include <math.h>
#include <stdlib.h>

#include "Source/entity/entity_physical.h"
#include "unsorted/fn_008cc620_object.h"
#include "unsorted/tApp3dBase.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tWinClockGlobal.h"

#include "unsorted/tTargetRedicle.h"
















class tGornBaseRedicle : public tTargetRedicle
{
public:
	virtual void fn_004985c1(tView3D *view, bool flip, int index);
	virtual void fn_00498e18(tView3D *view) = 0;
};

class tGornRedicle : public tGornBaseRedicle
{
public:
	virtual void fn_00498ebf(tEntity *entity, tView3D *view, int value);
	virtual void fn_00498e18(tView3D *view);
};

class tGornOutlinedRedicle : public tGornBaseRedicle
{
public:
	virtual void fn_00498ebf(tEntity *entity, tView3D *view, int value);
	virtual void fn_00498e18(tView3D *view);
};

// HYPOTHESIS: both signatures are read from the calls in 0x00498ebf; the second returns an angle
// in radians.
void fn_00498502();
float fn_004988d9(int a, int b);

// MATCH-ONLY: defined at the end of the file, so that the initializers below read it at run time.
extern const float g_007a0968;
const float g_007a096c = 10.0f;
const float g_007a0970 = 1.0f / 32.0f;
const float g_007a0974 = 2.0f;

extern float g_0084ed70;	// the radius on the screen
extern float g_0084ed74;
extern long g_0084ed78[3];	// HYPOTHESIS: three targeting reticle texture handles
extern tPoint2 g_00917320[32];	// the outline, for a radius of 1
extern float g_00917420;
extern float g_00917424;
extern float g_00917428;
extern float g_0091742c;
extern float g_00917430;
extern float g_00917438;
extern float g_0091743c;
extern float g_00917440;
extern tMatrix gMatrix_00917448;
extern float g_00917490[3][4];	// HYPOTHESIS: the marker's texture rectangles: left, top, right, bottom
// HYPOTHESIS: two pairs of angles in radians; fn_004988d9 takes each value as a dword.
extern float g_009174c0[2];
extern float g_009174c8[2];
extern char g_009174d0;
extern float g_009174d4;	// the time in seconds at which the entity was first marked
extern bool g_0091a230;
extern int g_0091a234;
extern tMatrix gMatrix_0092f528;
extern tMatrix gMatrix_0092f5b8;
extern tEntityMgr g_008e1060;

float fn_004baeb1( float value );

void fn_004bd431();

// HYPOTHESIS: the exit registration VC6 writes for the matrix below, whose destructor is empty
// (the lone `ret` at 0x004bd431). Written as a function: with a destructor declared on tMatrix,
// the local matrices of this file change.
// FUNCTION: STARFLEETOP 0x004982cf
void fn_004982cf()
{
	atexit( fn_004bd431 );
}

// FUNCTION: STARFLEETOP 0x004982e0
tMatrix gMatrix_00917448;

// HYPOTHESIS: the pixel positions of the marker's texture rectangles, held in constants, as in
// fn_00496000.cpp: the original loads each one from memory.
extern float g_007962f8;	// 10.0f
extern const float g_007a08f4;
extern const float g_007a091c;
extern const float g_007a0978;
extern const float g_007a097c;
extern const float g_007a0980;
extern const float g_007a0984;

// MATCH-ONLY: a macro because the manifest tool reads a global's definition only when its line
// holds no brace or parenthesis.
#define g_00917490_VALUE { \
	{ fn_004baeb1( g_007a091c ), fn_004baeb1( g_007a0984 ), fn_004baeb1( g_007a0984 ), fn_004baeb1( g_007962f8 ) }, \
	{ fn_004baeb1( g_007a0980 ), fn_004baeb1( g_007a0984 ), fn_004baeb1( g_007a08f4 ), fn_004baeb1( g_007962f8 ) }, \
	{ fn_004baeb1( g_007a097c ), fn_004baeb1( g_007a0984 ), fn_004baeb1( g_007a0978 ), fn_004baeb1( g_007962f8 ) } }
// FUNCTION: STARFLEETOP 0x004982f7
float g_00917490[3][4] = g_00917490_VALUE;

// HYPOTHESIS: a colour of the Gorn reticle, the three floats declared above as one object.
// MATCH-ONLY: the initial value is a macro because the manifest tool reads a global's definition
// only when its line holds no parenthesis.
#define g_colour_00917438_VALUE tPoint3( fn_004baeb1( 0.0f ), fn_004baeb1( 192.0f ), fn_004baeb1( 0.0f ) )
// FUNCTION: STARFLEETOP 0x004983ef
tPoint3 g_colour_00917438 = g_colour_00917438_VALUE;

// HYPOTHESIS: a second colour of the Gorn reticle, the three floats at 0x00917428 as one object.
// MATCH-ONLY: a macro for the same reason as above.
#define g_colour_00917428_VALUE tPoint3( fn_004baeb1( 229.0f ), fn_004baeb1( 204.0f ), fn_004baeb1( 0.0f ) )
// FUNCTION: STARFLEETOP 0x0049843b
tPoint3 g_colour_00917428 = g_colour_00917428_VALUE;

extern const double g_007a0998;
extern const double g_007a09a0;
extern const double g_007a09a8;
extern const double g_007a09b0;
extern const double g_007a0960;
extern const float g_00795e40;

// FUNCTION: STARFLEETOP 0x0049848b
float g_00917424 = g_007a0968;

// MATCH-ONLY: the initial values are macros because the manifest tool reads a global's definition
// only when its line holds no brace or parenthesis. The factors are written in the order that
// gives the original's loads; in the second element VC6 loads g_007a0960 first only when that
// read is volatile.
#define g_009174c0_VALUE { g_007a09a0 * g_007a0960, *(const volatile double *)&g_007a0960 * g_007a0998 }
// FUNCTION: STARFLEETOP 0x0049849b
float g_009174c0[2] = g_009174c0_VALUE;

#define g_009174c8_VALUE { g_007a09b0 * g_007a0960, *(const volatile double *)&g_007a0960 * g_007a09a8 }
// FUNCTION: STARFLEETOP 0x004984c5
float g_009174c8[2] = g_009174c8_VALUE;

// FUNCTION: STARFLEETOP 0x004984ef
float g_00917420 = g_00795e40 * g_007a0968;

// FUNCTION: STARFLEETOP 0x00498502
void fn_00498502()
{
	if (!g_009174d0)
	{
		g_0084ed78[0] = g_008cc620->vfunction2("assets/textures/TargetingRedicles.bmp", 1, 0, 0);
		g_0084ed78[1] = g_008cc620->vfunction2("assets/textures/TargetingRedicles-noise1.bmp", 1, 0, 0);
		g_0084ed78[2] = g_008cc620->vfunction2("assets/textures/TargetingRedicles-noise2.bmp", 1, 0, 0);
		for (int i = 0; i < 32; i++)
		{
			g_00917320[i].x = cos(i * g_007a0970 * kPi * 2.0);
			g_00917320[i].y = sin(i * g_007a0970 * kPi * 2.0);
		}
	}
	g_009174d0 = 1;
}

// FUNCTION: STARFLEETOP 0x004985c1
void tGornBaseRedicle::fn_004985c1(tView3D *view, bool flip, int index)
{
	int sign = flip ? -1 : 1;

	if (g_0091a234)
		view->mPrimitiveTexID(g_0084ed78[g_0091a230 ? 1 : 2]);
	else
		view->mPrimitiveTexID(g_0084ed78[0]);
	view->mVtxColor(fn_004bcaa7(), fn_004bcaa7(), fn_004bcaa7());

	tPoint3 points[4] =
	{
		tPoint3(0.0f, 0.0f, 0.0f),
		tPoint3(g_00917424 * 0.375f, 0.0f, 0.0f),
		tPoint3(g_00917424 * 0.375f, g_00917424 * 1.125f, 0.0f),
		tPoint3(0.0f, g_00917424 * 1.125f, 0.0f)
	};
	tMatrix matrix;
	matrix.mIdentity();
	matrix.mScale(sign, sign, sign);
	if (g_0084ed70 <= g_00917424 * 1.125f && g_0084ed74 < 1.0f)
	{
		matrix.mTranslate(0.0f, -(g_00917424 * 1.125f) - g_00917424 * 0.15f, 0.0f);
		matrix.mRotZRadians(asin(g_0084ed70 / (g_00917424 * 1.125f)));
	}
	else
	{
		matrix.mTranslate(0.0f, -g_0084ed70 - g_00917424 * 0.15f, 0.0f);
		matrix.mRotZRadians(fn_004988d9(*(int *)&g_009174c8[0], *(int *)&g_009174c8[1]));
	}
	matrix.mTranslate(-0.66f * (g_00917424 * 0.375f), -0.2f * (g_00917424 * 1.125f), 0.0f);
	for (int i = 0; i < 4; i++)
		matrix.mTransform(points[i]);

	view->mBeginPrimitive((ePrimitiveType)7);
	view->mVtxTexCoord(g_00917490[index][0], g_00917490[index][1]);
	view->mVtxCoord(points[0].x, points[0].y, points[0].z);
	view->mVtxTexCoord(g_00917490[index][2], g_00917490[index][1]);
	view->mVtxCoord(points[1].x, points[1].y, points[1].z);
	view->mVtxTexCoord(g_00917490[index][2], g_00917490[index][3]);
	view->mVtxCoord(points[2].x, points[2].y, points[2].z);
	view->mVtxTexCoord(g_00917490[index][0], g_00917490[index][3]);
	view->mVtxCoord(points[3].x, points[3].y, points[3].z);
	view->mEndPrimitive();
}

// Goes from b to a as the radius on the screen grows from g_00917420 to 64.
// FUNCTION: STARFLEETOP 0x004988d9
float fn_004988d9(int a, int b)
{
	// MATCH-ONLY: the two dwords hold floats; declaring them float changes the code of the two
	// callers in this file.
	float high = *(float *)&a;
	float low = *(float *)&b;
	if (g_0084ed70 < g_00917420)
		return low;
	if (g_0084ed70 > g_007a0968)
		return high;
	return (g_0084ed70 - g_00917420) / (g_007a0968 - g_00917420) * (high - low) + low;
}

// HYPOTHESIS: the object is unnamed; its class is read from the vftable it stores (0x007a09c8).
// FUNCTION: STARFLEETOP 0x00498934
tGornRedicle g_00917308;

// MATCH-ONLY: a pointer initialised from an address alone is filled in at link time; the
// original stores it at startup, as VC6 does when an inline function supplies the value.
static inline tTargetRedicle* fn_emit_00498955()
{
	return &g_00917308;
}

// MATCH-ONLY: the manifest tool reads a global's definition only when it has no parenthesis.
#define fn_emit_00498955_value fn_emit_00498955()

// HYPOTHESIS: a pointer to the reticle object; its name and type are not known.
// FUNCTION: STARFLEETOP 0x00498955
tTargetRedicle* g_00917300 = fn_emit_00498955_value;

// FUNCTION: STARFLEETOP 0x00498960
void tGornRedicle::fn_00498e18(tView3D *view)
{
	view->mPrimitiveTexID(0);
	view->mBeginPrimitive((ePrimitiveType)7);
	for (int i = 0; i < 32; i++)
	{
		int next = i + 1;
		if (next >= 32)
			next = 0;
		float outer = g_0084ed70;
		float inner = outer - g_00917424 * 0.075f;
		view->mVtxColor(fn_004bcaa7() * g_00917438, fn_004bcaa7() * g_0091743c, fn_004bcaa7() * g_00917440);
		view->mVtxCoord(outer * g_00917320[i].x, outer * g_00917320[i].y, 0.0f);
		view->mVtxCoord(outer * g_00917320[next].x, outer * g_00917320[next].y, 0.0f);
		view->mVtxColor(fn_004bcaa7() * g_00917438 * 0.15f, fn_004bcaa7() * g_0091743c * 0.15f, fn_004bcaa7() * g_00917440 * 0.15f);
		view->mVtxCoord(inner * g_00917320[next].x, inner * g_00917320[next].y, 0.0f);
		view->mVtxCoord(inner * g_00917320[i].x, inner * g_00917320[i].y, 0.0f);
	}
	view->mEndPrimitive();
}

// FUNCTION: STARFLEETOP 0x00498b1f
void tGornRedicle::fn_00498ebf(tEntity *entity, tView3D *view, int value)
{
	g_0091a234 = value;
	fn_00498502();
	if (entity && view)
	{
		tPhysicalEntity *physical = (tPhysicalEntity *)g_008e1060.fn_00424a24(entity);
		if (physical)
		{
			if (physical->fID != field_08)
			{
				field_08 = physical->fID;
				g_009174d4 = tWinClockGlobal::Instance()->GetCurrentSystemTimeInSeconds();
			}
			view->mSetCameraMtx(gMatrix_00917448);
			view->mSetModelMtx(gMatrix_00917448);

			tPoint3 pos = physical->vfunction29(tPoint3(0.0f, 0.0f, 0.0f), false);
			gMatrix_0092f5b8.mTransform(pos);
			tPoint4 screen;
			gMatrix_0092f528.mTransform(screen, pos);
			float scale = 1.0f / screen.w;
			field_0c.x = screen.x * scale;
			field_0c.y = screen.y * scale;
			field_0c.z = 0.0f;

			tPoint3 edge = pos + tPoint3(entity->vfunction14(), 0.0f, 0.0f);
			gMatrix_0092f528.mTransform(screen, edge);
			g_0084ed70 = fabs(screen.x / screen.w - field_0c.x);
			if (g_0084ed70 < g_007a096c)
				g_0084ed70 = g_007a096c;
			else if (g_0084ed70 > field_04)
				g_0084ed70 = field_04;
			if (g_0084ed70 < g_007a0968)
				g_00917424 = g_0084ed70;
			else
				g_00917424 = g_007a0968;
			g_0084ed74 = (tWinClockGlobal::Instance()->GetCurrentSystemTimeInSeconds() - g_009174d4) * g_007a0974;
			if (g_0084ed74 < 1.0f)
				g_0084ed70 *= g_0084ed74;

			tMatrix matrix;
			matrix.mIdentity();
			matrix.mTranslate(field_0c.x, field_0c.y, field_0c.z);
			float ratio = g_0084ed70 / (g_00917424 * 1.125f);
			if (ratio < 1.0f && g_0084ed74 < 1.0f)
				matrix.mRotZRadians(fn_004988d9(*(int *)&g_009174c0[0], *(int *)&g_009174c0[1]) * ratio + kPi * 0.5);
			else
				matrix.mRotZRadians(fn_004988d9(*(int *)&g_009174c0[0], *(int *)&g_009174c0[1]) + kPi * 0.5);
			view->mSetModelMtx(matrix);

			unsigned char zTest = view->mEnableZTest(0);
			fn_00498e18(view);
			fn_004985c1(view, 1, g_0091a234 != 0);
			fn_004985c1(view, 0, g_0091a234 != 0);
			view->mEnableZTest(zTest);
			view->mSetCameraMtx(gMatrix_0092f5b8);
		}
	}
}

// HYPOTHESIS: the object is unnamed; its class is read from the vftable it stores (0x007a09d8).
// FUNCTION: STARFLEETOP 0x00498dec
tGornOutlinedRedicle g_009172e8;

// MATCH-ONLY: as the pointer to the other reticle above.
static inline tTargetRedicle* fn_emit_00498e0d()
{
	return &g_009172e8;
}

// MATCH-ONLY: the manifest tool reads a global's definition only when it has no parenthesis.
#define fn_emit_00498e0d_value fn_emit_00498e0d()

// HYPOTHESIS: a pointer to the reticle object; its name and type are not known.
// FUNCTION: STARFLEETOP 0x00498e0d
tTargetRedicle* g_009172e0 = fn_emit_00498e0d_value;

// FUNCTION: STARFLEETOP 0x00498e18
void tGornOutlinedRedicle::fn_00498e18(tView3D *view)
{
	view->mPrimitiveTexID(0);
	view->mVtxColor(fn_004bcaa7() * g_00917428, fn_004bcaa7() * g_0091742c, fn_004bcaa7() * g_00917430);
	view->mBeginPrimitive((ePrimitiveType)3);
	for (int i = 0; i < 32; i++)
		view->mVtxCoord(g_0084ed70 * g_00917320[i].x, g_0084ed70 * g_00917320[i].y, 0.0f);
	view->mEndPrimitive();
}

// FUNCTION: STARFLEETOP 0x00498ebf
void tGornOutlinedRedicle::fn_00498ebf(tEntity *entity, tView3D *view, int value)
{
	g_0091a234 = value;
	fn_00498502();
	if (entity && view)
	{
		tPhysicalEntity *physical = (tPhysicalEntity *)g_008e1060.fn_00424a24(entity);
		if (physical)
		{
			view->mSetCameraMtx(gMatrix_00917448);
			view->mSetModelMtx(gMatrix_00917448);

			tPoint3 pos = physical->vfunction29(tPoint3(0.0f, 0.0f, 0.0f), false);
			gMatrix_0092f5b8.mTransform(pos);
			tPoint4 screen;
			gMatrix_0092f528.mTransform(screen, pos);
			float scale = 1.0f / screen.w;
			field_0c.x = screen.x * scale;
			field_0c.y = screen.y * scale;
			field_0c.z = 0.0f;

			tPoint3 edge = pos + tPoint3(entity->vfunction14(), 0.0f, 0.0f);
			gMatrix_0092f528.mTransform(screen, edge);
			g_0084ed70 = fabs(screen.x / screen.w - field_0c.x);
			if (g_0084ed70 < g_007a096c)
				g_0084ed70 = g_007a096c;
			else if (g_0084ed70 > field_04)
				g_0084ed70 = field_04;
			if (g_0084ed70 < g_007a0968)
				g_00917424 = g_0084ed70;
			else
				g_00917424 = g_007a0968;
			g_0084ed74 = 1.0f;

			tMatrix matrix;
			matrix.mIdentity();
			matrix.mTranslate(field_0c.x, field_0c.y, field_0c.z);
			float ratio = g_0084ed70 / (g_00917424 * 1.125f);
			if (ratio < 1.0f && g_0084ed74 < 1.0f)
				matrix.mRotZRadians(fn_004988d9(*(int *)&g_009174c0[0], *(int *)&g_009174c0[1]) * ratio + kPi * 0.5);
			else
				matrix.mRotZRadians(fn_004988d9(*(int *)&g_009174c0[0], *(int *)&g_009174c0[1]) + kPi * 0.5);
			view->mSetModelMtx(matrix);

			unsigned char zTest = view->mEnableZTest(0);
			fn_00498e18(view);
			fn_004985c1(view, 1, 2);
			fn_004985c1(view, 0, 2);
			view->mEnableZTest(zTest);
			view->mSetCameraMtx(gMatrix_0092f5b8);
		}
	}
}

const float g_007a0968 = 64.0f;
