// Unit:      unsorted/fn_004EC752.cpp
// Functions: 0x004ec752 to 0x004ecc82, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tFx_ADDBlast.h"
#include "unsorted/tApp3dBase.h"
#include "unsorted/tObject_0040ce21.h"

extern const float g_007a9780;	// half the width of the flash
extern tMatrix gMatrix_0092f308;
extern tMatrix gMatrix_0092f5b8;
extern float g_0092f360[15][4];	// HYPOTHESIS: a set of texture coordinates for each of 15 frames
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

// HYPOTHESIS: makes the effect from a float, taken to be its size, and builds a report object once.
// FUNCTION: STARFLEETOP 0x004ecc82
tFx_ADDBlast *fn_004ecc82( float aValue )
{
	static tObject_0040ce21 report( "Oh my, what will we do" );
	return new tFx_ADDBlast( aValue );
}
