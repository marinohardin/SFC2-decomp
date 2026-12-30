#include "unsorted/tFx_IonStorm.h"

// FUNCTION: STARFLEETOP 0x004fc7ff
float tFx_IonStorm::vfunction14()
{
	return m_94;
}

#include <math.h>
#include <stdlib.h>
#include "unsorted/tApp3dBase.h"

extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime();

float fn_004fc632();

extern float g_0092f61c;	// HYPOTHESIS: the effects' clock
extern float g_009461d8;	// HYPOTHESIS: the type (scales the time left until a point's nextTime)
extern tMatrix gMatrix_0092f5b8;
extern tMatrix gMatrix_009461e0;
extern long g_00857d80;	// the texture's handle, negative until it is loaded

// MATCH-ONLY: an inline helper, its original name unknown; it rises from 0 to 1 at 0.5 and falls back to 0 at 1.
inline float fn_emit_004fc806(float t)
{
	if (t < 0.0f || t > 1.0f)
		return 0.0f;
	if (t < 0.5f)
		return t * 2.0f;
	return 1.0f - (t - 0.5f) * 2.0f;
}

// FUNCTION: STARFLEETOP 0x004fc806
void tFx_IonStorm::vfunction2(void *a)
{
	tView3D *view = (tView3D *)a;
	if (!vfunction6() || !(view->mGetCaps() & 0x20))
		return;

	srand(field_30 + 13);
	unsigned char blend = view->mEnableGlobalBlend(1);
	unsigned int cull = view->mSetCullMode(0);
	view->mSetCameraMtx(gMatrix_009461e0);
	view->mSetModelMtx(gMatrix_009461e0);
	view->mPrimitiveTexID(g_00857d80);
	view->mBeginPrimitive((ePrimitiveType)7);
	for (int i = 0; i < 8; i++)
	{
		tPoint3 pos(fn_004fc632() * 100.0f - 50.0f, fn_004fc632() * 100.0f - 50.0f, fn_004fc632() * 50.0f - 25.0f);
		float total = 0.0f;
		for (int j = 0; j < 3; j++)
		{
			tPoint3 delta = field_34[j].pos - pos;
			float distance = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
			float light = fn_emit_004fc806(1.0f - (field_34[j].nextTime - g_0092f61c) * g_009461d8);
			if (distance > 1.0f)
				light = light / (sqrt(distance) * 0.005f + distance * 0.01f + 1.0f);
			if (light > 1.0f)
				light = 1.0f;
			total += light;
		}
		if (total > 1.0f)
			total = 1.0f;

		float range = fn_004fc632() * 0.5f;
		tPoint3 color(fn_004fc632() * range + total, fn_004fc632() * range + total, range + total);
		if (color.x > 1.0f)
			color.x = 1.0f;
		if (color.y > 1.0f)
			color.y = 1.0f;
		if (color.z > 1.0f)
			color.z = 1.0f;
		view->mVtxColor(color.x, color.y, color.z);

		pos += field_20;
		gMatrix_0092f5b8.mTransform(pos);
		view->mVtxTexCoord(0.0f, 0.0f);
		view->mVtxCoord(pos.x - 50.0f, pos.y - 50.0f, pos.z);
		view->mVtxTexCoord(1.0f, 0.0f);
		view->mVtxCoord(pos.x + 50.0f, pos.y - 50.0f, pos.z);
		view->mVtxTexCoord(1.0f, 1.0f);
		view->mVtxCoord(pos.x + 50.0f, pos.y + 50.0f, pos.z);
		view->mVtxTexCoord(0.0f, 1.0f);
		view->mVtxCoord(pos.x - 50.0f, pos.y + 50.0f, pos.z);
	}
	view->mEndPrimitive();

	srand(timeGetTime());
	for (int k = 0; k < 3; k++)
		field_34[k].fn_004fc649();
	view->mSetCullMode(cull);
	view->mEnableGlobalBlend(blend);
}
