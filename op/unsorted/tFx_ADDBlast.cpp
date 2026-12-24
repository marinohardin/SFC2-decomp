#define tvectormath_all_members	1
#include "unsorted/tFx_ADDBlast.h"
#include "unsorted/t3DVisual.h"
#include "unsorted/tApp3dBase.h"
#include "unsorted/fn_0090be9c_type.h"

extern float g_0092f61c;
extern tMatrix gMatrix_0092f5b8;

// FUNCTION: STARFLEETOP 0x004ec345
tFx_ADDBlast::tFx_ADDBlast(float a)
{
	field_0e = 1;
	fn_004ec2a9();
	field_20 = a;
	field_24 = g_0092f61c;
	field_28.mSet(0.0f, 0.0f, 0.0f);
	field_34.mSet(0.0f, 0.0f, 0.0f);
	field_40.mSet(0.0f, 0.0f, 0.0f);
	field_4c.mSet(0.0f, 0.0f, 0.0f);
	field_64 = 0.0f;
}

// FUNCTION: STARFLEETOP 0x004ec3ce
void tFx_Base::vfunction5()
{
	field_0d = 1;
}

// FUNCTION: STARFLEETOP 0x004ec3d3
float tFx_Base::vfunction8()
{
	return field_10;
}

// FUNCTION: STARFLEETOP 0x004ec3d7
bool tFx_Base::vfunction9()
{
	return field_0c == 0;
}

// FUNCTION: STARFLEETOP 0x004ec3e0
void tFx_Base::vfunction10()
{
	field_0c = 1;
}

// FUNCTION: STARFLEETOP 0x004ec3e5
void t3DVisual::vfunction9(int param_1, int param_2, int param_3)
{
}

// FUNCTION: STARFLEETOP 0x004ec3ed
void tFx_ADDBlast::vfunction12(const tPoint3 &p, const tPoint3 &p2, float a)
{
	vfunction5();
	if (field_28 != p2)
	{
		field_28 = p2;
		field_34 = p2 + tPoint3(g_0090be9c->fn_004105b4() * 2.5f - 1.25f,
		                        g_0090be9c->fn_004105b4() * 2.5f - 1.25f,
		                        g_0090be9c->fn_004105b4() * 2.5f - 1.25f);
		field_40 = p2 + tPoint3(g_0090be9c->fn_004105b4() * 2.5f - 1.25f,
		                        g_0090be9c->fn_004105b4() * 2.5f - 1.25f,
		                        g_0090be9c->fn_004105b4() * 2.5f - 1.25f);
		field_4c = p2 + tPoint3(g_0090be9c->fn_004105b4() * 2.5f - 1.25f,
		                        g_0090be9c->fn_004105b4() * 2.5f - 1.25f,
		                        g_0090be9c->fn_004105b4() * 2.5f - 1.25f);
		field_64 = a;
		field_14 = field_28;
	}
	field_58 = p;
}

// FUNCTION: STARFLEETOP 0x004ec5c3
void tFx_ADDBlast::vfunction13()
{
	tPoint3 delta = field_58 - field_28;
	field_10 = delta.mLength() * 0.5f;
}

// FUNCTION: STARFLEETOP 0x004ec5f0
void tFx_ADDBlast::vfunction2(void *a)
{
	tView3D *view = (tView3D *)a;	// HYPOTHESIS: the argument is the 3D view (the slots called are tView3D's)
	if (!vfunction6())
		return;

	unsigned char blend = view->mEnableGlobalBlend(1);
	unsigned int shade = view->mSetShadeMode(5);
	unsigned int cull = view->mSetCullMode(0);
	unsigned char lighting = view->mEnableLighting(1);

	float age = g_0092f61c - field_24;
	float time = age < field_20 ? age : field_20;
	int last = -1;	// the original never reads it after the loop
	for (int i = 0; i < 4; i++)
	{
		field_68[i] = time - i * 0.25;
		if (field_68[i] > 0.0f && field_68[i] <= 0.5)
		{
			if (last < i)
				last = i;
			fn_004ec752((&field_28)[i], field_68[i], view);
			fn_004ec922((&field_28)[i], field_68[i], view);
			fn_004ec922((&field_28)[i], field_68[i] * 0.5f, view);
		}
	}

	view->mEnableLighting(lighting);
	view->mEnableGlobalBlend(blend);
	view->mSetCullMode(cull);
	view->mSetShadeMode(shade);
	view->mSetCameraMtx(gMatrix_0092f5b8);
}

// FUNCTION: STARFLEETOP 0x00504078
float t3DVisual::vfunction26()
{
	return 0.0f;
}

// FUNCTION: STARFLEETOP 0x005113b4
void tFx_Base::vfunction7(float a)
{
	field_10 = a;
}
