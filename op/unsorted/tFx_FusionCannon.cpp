// Unit:      unsorted/tFx_FusionCannon.cpp

#include "unsorted/tFx_FusionCannon.h"
extern float g_0092f61c;

// FUNCTION: STARFLEETOP 0x004f46b4
tFx_FusionCannon::tFx_FusionCannon(float a)
{
	field_20 = g_0092f61c;
	field_3c = 0.0f;
	field_40 = a;
}

// FUNCTION: STARFLEETOP 0x004f46dc
void tFx_FusionCannon::vfunction12(const tPoint3 &aPoint, const tPoint3 &anotherPoint, float a)
{
	vfunction5();
	field_24 = aPoint;
	field_30 = anotherPoint;
	field_3c = a;
}

#include "unsorted/tApp3dBase.h"

extern tMatrix gMatrix_0092f5b8;
extern tMatrix gMatrix_009342e8;
extern long g_0092f614;
extern const float g_007aa328;	// 20.0f, added to the beam's length
extern const float g_007aa32c;	// 0.05f, the age at which the beam has its full length
extern const float g_007aa330;	// 0.051f, the age at which it starts to shrink
extern const float g_007aa334;	// 5.0f, half the size of the flash
// HYPOTHESIS: texture corners (left, top, right, bottom), one set per frame.
extern float g_00934330[16][4];
extern float g_00934430[8][4];

// Draws the beam as two crossed triangles from its far end, then the flash at its start.
// FUNCTION: STARFLEETOP 0x004f4719
void tFx_FusionCannon::vfunction2(void *a)
{
	tView3D *view = (tView3D *)a;	// HYPOTHESIS: the argument is the 3D view (the slots called are tView3D's)
	if (!vfunction6())
		return;

	tPoint3 dir = field_30 - field_24;
	if (dir.x == 0.0f && dir.y == 0.0f && dir.z == 0.0f)
		return;

	view->mSetCameraMtx(gMatrix_0092f5b8);
	view->mSetModelMtx(gMatrix_009342e8);
	unsigned char blend = view->mEnableGlobalBlend(1);
	unsigned int shade = view->mSetShadeMode(3);
	unsigned int cull = view->mSetCullMode(0);

	tPoint3 right = dir % tPoint3(0.0f, 0.0f, 1.0f);
	right.mNormalize();
	right *= 2.0f;
	tPoint3 up = dir % right;
	up.mNormalize();
	up *= 2.0f;

	float t = g_0092f61c * 4.0f;
	t -= (int)t;
	int frame = (int)(t < 1.0f ? t * 16.0f : 15.0f);

	float age = g_0092f61c - field_20;
	age = age < field_40 ? age / field_40 : 1.0f;

	view->mPrimitiveTexID(g_0092f614);
	float length = dir.mLength() + g_007aa328;
	dir.mNormalize();
	if (age < g_007aa32c)
	{
		view->mVtxColor(1.0f, 1.0f, 1.0f);
		dir *= length * age / g_007aa32c;
	}
	else if (age < g_007aa330)
	{
		view->mVtxColor(1.0f, 1.0f, 1.0f);
		dir *= length;
	}
	else
	{
		age = 1.0f - (age - g_007aa330) / (1.0f - g_007aa330);
		dir *= length * age;
		view->mVtxColor(age * 0.5f, age * 0.5f, age * 0.5f);
	}

	view->mBeginPrimitive((ePrimitiveType)4);
	view->mVtxTexCoord((g_00934330[frame][0] + g_00934330[frame][2]) * 0.5f, g_00934330[frame][1]);
	view->mVtxCoord(field_24 + dir);
	view->mVtxTexCoord(g_00934330[frame][0], g_00934330[frame][3]);
	view->mVtxCoord(field_24 + right);
	view->mVtxTexCoord(g_00934330[frame][2], g_00934330[frame][3]);
	view->mVtxCoord(field_24 - right);

	view->mVtxTexCoord((g_00934330[frame][0] + g_00934330[frame][2]) * 0.5f, g_00934330[frame][1]);
	view->mVtxCoord(field_24 + dir);
	view->mVtxTexCoord(g_00934330[frame][0], g_00934330[frame][3]);
	view->mVtxCoord(field_24 + up);
	view->mVtxTexCoord(g_00934330[frame][2], g_00934330[frame][3]);
	view->mVtxCoord(field_24 - up);
	view->mEndPrimitive();

	frame &= 7;
	tPoint3 pos = field_24;
	gMatrix_0092f5b8.mTransform(pos);
	view->mSetCameraMtx(gMatrix_009342e8);
	view->mSetModelMtx(gMatrix_009342e8);
	view->mVtxColor(1.0f, 1.0f, 1.0f);
	view->mBeginPrimitive((ePrimitiveType)7);
	view->mVtxTexCoord(g_00934430[frame][0], g_00934430[frame][1]);
	view->mVtxCoord(pos.x - g_007aa334, pos.y - g_007aa334, pos.z);
	view->mVtxTexCoord(g_00934430[frame][2], g_00934430[frame][1]);
	view->mVtxCoord(pos.x + g_007aa334, pos.y - g_007aa334, pos.z);
	view->mVtxTexCoord(g_00934430[frame][2], g_00934430[frame][3]);
	view->mVtxCoord(pos.x + g_007aa334, pos.y + g_007aa334, pos.z);
	view->mVtxTexCoord(g_00934430[frame][0], g_00934430[frame][3]);
	view->mVtxCoord(pos.x - g_007aa334, pos.y + g_007aa334, pos.z);
	view->mEndPrimitive();

	view->mEnableGlobalBlend(blend);
	view->mSetCullMode(cull);
	view->mSetShadeMode(shade);
	view->mSetCameraMtx(gMatrix_0092f5b8);
}
