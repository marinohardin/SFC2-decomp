// Unit:      unsorted/tFx_MineBlast.cpp
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
#define tvectormath_all_members	1
#include "unsorted/tFx_MineBlast.h"
#include "unsorted/tPrimitiveSphere.h"

extern float g_0092f61c;
#include "unsorted/g_009463a8_Owner.h"

// FUNCTION: STARFLEETOP 0x004fe28d
tFx_MineBlast::tFx_MineBlast(float aScale)
{
	field_0e = 1;
	fn_004fe1f1();
	field_60 = aScale;
	field_64 = g_0092f61c;
	field_68.mSet(0.0f, 0.0f, 0.0f);
	field_74 = 0.0f;
}

// FUNCTION: STARFLEETOP 0x004fe2f1
void tFx_MineBlast::vfunction12(const tPoint3 &aFrom, const tPoint3 &aTo, float aScale)
{
	vfunction5();
	field_68 = aFrom;
	field_74 = aScale;
	field_14 = field_68;
}

// FUNCTION: STARFLEETOP 0x004fe32b
void tFx_MineBlast::vfunction13()
{
	field_10 = (g_0092f61c - field_64) * 10.0f;
}

// FUNCTION: STARFLEETOP 0x004fe33e
void tFx_MineBlast::vfunction16(tView3D *view)
{
	unsigned char oldBlend = view->mEnableGlobalBlend(true);
	unsigned int oldShade = view->mSetShadeMode(5);
	unsigned int oldCull = view->mSetCullMode(1);
	unsigned char oldLighting = view->mEnableLighting(true);
	float age = g_0092f61c - field_64;

	for (int i = 0; i < 3; i++)
	{
		float time = 3.0f / (i + 1) * age;
		float size = (time + 1.0f) * 10.0f;
		float scale = size * 0.5f;
		float invScale = 1.0f / scale;
		tMatrix mtx;

		mtx.mIdentity();
		mtx.mTranslate(field_68.x, field_68.y, field_68.z);
		mtx.mScale(scale, scale, scale);
		g_009463a8_Owner::g_009463a8.vfunction10(mtx);

		float fade = 1.0f - time / field_60;
		if (fade > 0.0f)
		{
			tGLRgbQuad color;
			color.field_0x02 = color.field_0x01 = color.field_0x00 = (unsigned char)(fade * 255.0f);
			color.field_0x03 = 255;
			g_009463a8_Owner::g_009463a8.vfunction8((int *)&color);
			g_009463a8_Owner::g_009463a8.vfunction4(view);
		}

		mtx.mIdentity();
		mtx.mScale(invScale, invScale, invScale);
		mtx.mTranslate(-field_68.x, -field_68.y, -field_68.z);
		g_009463a8_Owner::g_009463a8.vfunction10(mtx);
	}

	view->mEnableLighting(oldLighting);
	view->mEnableGlobalBlend(oldBlend);
	view->mSetCullMode(oldCull);
	view->mSetShadeMode(oldShade);
}

extern const float g_007aa750;	// half the width of the flash
extern tMatrix gMatrix_0092f5b8;
extern tMatrix gMatrix_009463e0;
extern float g_00946438[15][4];	// HYPOTHESIS: a set of texture coordinates for each of 15 frames
extern long g_00946528;

// FUNCTION: STARFLEETOP 0x004fe513
void tFx_MineBlast::vfunction2(void *a)
{
	tView3D *view = (tView3D *)a;
	if (!vfunction6())
		return;

	unsigned char blend = view->mEnableGlobalBlend(1);
	unsigned int shade = view->mSetShadeMode(5);
	unsigned int cull = view->mSetCullMode(0);
	unsigned char lighting = view->mEnableLighting(1);

	float age = g_0092f61c - field_64;
	float time = age < field_60 ? age : field_60;
	tPoint3 pos = field_68;
	gMatrix_0092f5b8.mTransform(pos);
	view->mSetCameraMtx(gMatrix_009463e0);
	view->mSetModelMtx(gMatrix_009463e0);

	time *= 1.25f;
	int frame = (int)(time * 15.0f);
	if (frame < 15)
	{
		view->mPrimitiveTexID(g_00946528);
		view->mVtxColor(1.0f, 1.0f, 1.0f);
		view->mBeginPrimitive((ePrimitiveType)7);
		view->mVtxTexCoord(g_00946438[frame][0], g_00946438[frame][1]);
		view->mVtxCoord(pos.x - g_007aa750, pos.y - g_007aa750, pos.z);
		view->mVtxTexCoord(g_00946438[frame][2], g_00946438[frame][1]);
		view->mVtxCoord(pos.x + g_007aa750, pos.y - g_007aa750, pos.z);
		view->mVtxTexCoord(g_00946438[frame][2], g_00946438[frame][3]);
		view->mVtxCoord(pos.x + g_007aa750, pos.y + g_007aa750, pos.z);
		view->mVtxTexCoord(g_00946438[frame][0], g_00946438[frame][3]);
		view->mVtxCoord(pos.x - g_007aa750, pos.y + g_007aa750, pos.z);
		view->mEndPrimitive();
	}

	view->mEnableLighting(lighting);
	view->mEnableGlobalBlend(blend);
	view->mSetCullMode(cull);
	view->mSetShadeMode(shade);
	view->mSetCameraMtx(gMatrix_0092f5b8);
}
