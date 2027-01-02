// Unit:      unsorted/tFx_ADDBlast_004EC752.cpp
// Functions: 0x004ec752 to 0x004ecc82, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// MATCH-ONLY: tMatrix::mInverseTransform( tPoint3 & ) is declared under this switch.
#define tvectormath_all_members 1

#include <math.h>
#include "unsorted/tFx_ADDBlast.h"
#include "unsorted/tApp3dBase.h"
#include "unsorted/tObject_0040ce21.h"

extern const float g_007a9780;	// half the width of the flash
extern tMatrix gMatrix_0092f308;
extern tMatrix gMatrix_0092f5b8;
extern float g_0092f360[15][4];	// HYPOTHESIS: a set of texture coordinates for each of 15 frames
extern float g_0092f450[4];	// the streak's texture coordinates: u, v, u, v
#define g_0092f450 g_0092f450[0]
#define g_0092f454 (&g_0092f450)[1]
#define g_0092f458 (&g_0092f450)[2]
#define g_0092f45c (&g_0092f450)[3]
extern long g_0092f460;

// A member that ignores this: slot 2 of tFx_ADDBlast (0x004ec5f0) loads ecx for the call.
// FUNCTION: STARFLEETOP 0x004ec752
void tFx_ADDBlast::fn_004ec752(tPoint3 aPos, float aTime, tView3D *view)
{
	tPoint3 pos = aPos;
	gMatrix_0092f5b8.mTransform(pos);
	view->mSetCameraMtx(gMatrix_0092f308);
	view->mSetModelMtx(gMatrix_0092f308);

	aTime *= 2.0f;
	int frame = (int)(aTime * 15.0f);
	if (frame < 15)
	{
		view->mPrimitiveTexID(g_0092f460);
		view->mVtxColor(1.0f, 1.0f, 1.0f);
		view->mBeginPrimitive((ePrimitiveType)7);
		view->mVtxTexCoord(g_0092f360[frame][0], g_0092f360[frame][1]);
		view->mVtxCoord(pos.x - g_007a9780, pos.y - g_007a9780, pos.z);
		view->mVtxTexCoord(g_0092f360[frame][2], g_0092f360[frame][1]);
		view->mVtxCoord(pos.x + g_007a9780, pos.y - g_007a9780, pos.z);
		view->mVtxTexCoord(g_0092f360[frame][2], g_0092f360[frame][3]);
		view->mVtxCoord(pos.x + g_007a9780, pos.y + g_007a9780, pos.z);
		view->mVtxTexCoord(g_0092f360[frame][0], g_0092f360[frame][3]);
		view->mVtxCoord(pos.x - g_007a9780, pos.y + g_007a9780, pos.z);
		view->mEndPrimitive();
	}
}

// Draws the streak along the line from the point at +0x58 to aPos, turned to face the camera.
// FUNCTION: STARFLEETOP 0x004ec922
void tFx_ADDBlast::fn_004ec922(tPoint3 aPos, float aTime, tView3D *view)
{
	view->mSetCameraMtx(gMatrix_0092f5b8);
	view->mSetModelMtx(gMatrix_0092f308);

	tPoint3 dir = aPos - field_58;
	float length = sqrt(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
	if (length != 0.0f)
	{
		float scale = 1.0f / length;
		dir.x *= scale;
		dir.y *= scale;
		dir.z *= scale;

		tPoint3 eye(0.0f, 0.0f, 0.0f);
		tPoint3 ahead(0.0f, 0.0f, 1.0f);
		gMatrix_0092f5b8.mInverseTransform(eye);
		gMatrix_0092f5b8.mInverseTransform(ahead);

		tPoint3 up = ahead - eye;
		tPoint3 side = up % dir;
		up = side % dir;
		side.mNormalize();
		up.mNormalize();

		tMatrix facing(
			side.x, up.x, dir.x, 0.0f,
			side.y, up.y, dir.y, 0.0f,
			side.z, up.z, dir.z, 0.0f,
			0.0f, 0.0f, 0.0f, 1.0f);
		tMatrix mtx = facing;
		mtx.mPostTranslate(field_58.x, field_58.y, field_58.z);
		view->mSetModelMtx(mtx);

		length *= 2.0f;
		float distance = length * aTime;
		view->mPrimitiveTexID(g_0092f460);
		view->mVtxColor(1.0f, 1.0f, 1.0f);
		float streak = distance >= 7.5f ? 7.5f : distance;
		if (distance > 1.0f)
		{
			view->mBeginPrimitive((ePrimitiveType)7);
			view->mVtxTexCoord(g_0092f450, g_0092f45c);
			view->mVtxCoord(-0.1f, 0.0f, distance);
			view->mVtxTexCoord(g_0092f450, g_0092f454);
			view->mVtxCoord(0.1f, 0.0f, distance);
			view->mVtxTexCoord(g_0092f458, g_0092f454);
			view->mVtxCoord(0.1f, 0.0f, distance - streak);
			view->mVtxTexCoord(g_0092f458, g_0092f45c);
			view->mVtxCoord(-0.1f, 0.0f, distance - streak);
			view->mEndPrimitive();
		}
	}
}

// HYPOTHESIS: makes the effect from a float, taken to be its size, and builds a report object once.
// FUNCTION: STARFLEETOP 0x004ecc82
tFx_ADDBlast *fn_004ecc82( float aValue )
{
	static tObject_0040ce21 report( "Oh my, what will we do" );
	return new tFx_ADDBlast( aValue );
}

// The exit destructor of `report`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004ecce5 _$E2
