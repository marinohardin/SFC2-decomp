// Unit:      unsorted/tFx_MineBlast.cpp
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
#define tvectormath_all_members	1
#include "unsorted/tFx_MineBlast.h"
#include "unsorted/tPrimitiveSphere.h"

extern float g_0092f61c;
extern tPrimitiveSphere g_009463a8;	// the sphere every mine blast draws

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
		g_009463a8.vfunction10(mtx);

		float fade = 1.0f - time / field_60;
		if (fade > 0.0f)
		{
			tGLRgbQuad color;
			color.field_0x02 = color.field_0x01 = color.field_0x00 = (unsigned char)(fade * 255.0f);
			color.field_0x03 = 255;
			g_009463a8.vfunction8((int *)&color);
			g_009463a8.vfunction4(view);
		}

		mtx.mIdentity();
		mtx.mScale(invScale, invScale, invScale);
		mtx.mTranslate(-field_68.x, -field_68.y, -field_68.z);
		g_009463a8.vfunction10(mtx);
	}

	view->mEnableLighting(oldLighting);
	view->mEnableGlobalBlend(oldBlend);
	view->mSetCullMode(oldCull);
	view->mSetShadeMode(oldShade);
}
