// Unit:      unsorted/fn_00498000.cpp
// Functions: 0x004983ef to 0x00498ebf, 14 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include <math.h>

#include "Source/entity/entity_physical.h"
#include "unsorted/tApp3dBase.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tWinClockGlobal.h"

// HYPOTHESIS: the members are read from 0x00498b1f and 0x00498ebf only. The vftables of tGornRedicle and
// tGornOutlinedRedicle have three slots and share the second (0x004985c1); tTargetRedicle's
// has one.
class tTargetRedicle
{
public:
	// Slot 0: the entity marked, the view and a value kept at 0x0091a234.
	virtual void fn_00498ebf(tEntity *entity, tView3D *view, int value);

	// 0x004bcaa7, called on the reticle; it scales the three colour values.
	float fn_004bcaa7();

	float	field_04;	// the largest radius on the screen
	int	field_08;	// the ID of the entity last marked
	tPoint3	field_0c;	// the entity's position on the screen
};

class tGornBaseRedicle : public tTargetRedicle
{
public:
	virtual void fn_004985c1(tView3D *view, int a, int b);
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

const float g_007a0968 = 64.0f;
const float g_007a096c = 10.0f;
const float g_007a0974 = 2.0f;

extern float g_0084ed70;	// the radius on the screen
extern float g_0084ed74;
extern tPoint2 g_00917320[32];	// the outline, for a radius of 1
extern float g_00917424;
extern float g_00917428;
extern float g_0091742c;
extern float g_00917430;
extern float g_00917438;
extern float g_0091743c;
extern float g_00917440;
extern tMatrix gMatrix_00917448;
extern int g_009174c0;
extern int g_009174c4;
extern float g_009174d4;	// the time in seconds at which the entity was first marked
extern int g_0091a234;
extern tMatrix gMatrix_0092f528;
extern tMatrix gMatrix_0092f5b8;
extern tEntityMgr g_008e1060;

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
				matrix.mRotZRadians(fn_004988d9(g_009174c0, g_009174c4) * ratio + kPi * 0.5);
			else
				matrix.mRotZRadians(fn_004988d9(g_009174c0, g_009174c4) + kPi * 0.5);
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
				matrix.mRotZRadians(fn_004988d9(g_009174c0, g_009174c4) * ratio + kPi * 0.5);
			else
				matrix.mRotZRadians(fn_004988d9(g_009174c0, g_009174c4) + kPi * 0.5);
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
