#include <math.h>
#include "unsorted/tFx_PPDWave.h"
#include "unsorted/fn_0090be9c_type.h"
#include "unsorted/tApp3dBase.h"

void fn_00502b0a();
extern float g_0092f61c;

// FUNCTION: STARFLEETOP 0x00502b35
tFx_PPDWave::tFx_PPDWave()
{
	field_0e = 1;
	fn_00502b0a();
	field_20 = g_0092f61c;
	field_24.mSet(0.0f, 0.0f, 0.0f);
	field_30.mSet(0.0f, 0.0f, 0.0f);
	field_3c = 0.0f;
	field_44 = 1;
}

// FUNCTION: STARFLEETOP 0x00502b9c
void tFx_PPDWave::vfunction12(const tPoint3 &p, const tPoint3 &p2, float a)
{
	vfunction5();
	field_24 = p;
	field_30 = p2;
	field_3c = a;
	tPoint3 d = field_30 - field_24;
	if (field_3c < 0.0f)
	{
		field_3c = -field_3c;
		field_44 = 1;
	}
	else
		field_44 = 0;
	field_10 = d.mLength() * 0.5f;
	field_14 = (field_24 + field_30) * 0.5f;
}

extern tMatrix gMatrix_0092f5b8;
extern tMatrix gMatrix_009672f0;

// FUNCTION: STARFLEETOP 0x00502c54
void tFx_PPDWave::vfunction2(void *a)
{
	tView3D *view = (tView3D *)a;	// HYPOTHESIS: the argument is the 3D view (the slots called are tView3D's)

	if (vfunction6())
	{
		view->mSetCameraMtx(gMatrix_0092f5b8);
		view->mSetModelMtx(gMatrix_009672f0);

		tPoint3 dir = field_30 - field_24;
		float length = sqrt(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
		if (length != 0.0f)
		{
			float scale = 1.0f / length;
			dir.x *= scale;
			dir.y *= scale;
			dir.z *= scale;

			tPoint3 up(0.0f, 0.0f, 1.0f);
			tPoint3 side = up % dir;
			up = side % dir;
			side.mNormalize();
			up.mNormalize();

			tMatrix rotation(
				side.x, up.x, dir.x, 0.0f,
				side.y, up.y, dir.y, 0.0f,
				side.z, up.z, dir.z, 0.0f,
				0.0f, 0.0f, 0.0f, 1.0f);
			tMatrix model = rotation;
			model.mPostTranslate(field_24.x, field_24.y, field_24.z);
			view->mSetModelMtx(model);

			field_40 = (0.5 - fabs(0.5f - field_3c)) * (g_0090be9c->fn_004105b4() * 0.5f + 1.0f);

			unsigned char blend = view->mEnableGlobalBlend(1);
			unsigned int shade = view->mSetShadeMode(5);
			unsigned int cull = view->mSetCullMode(0);
			unsigned char lighting = view->mEnableLighting(1);

			vfunction16(view, length);

			view->mEnableLighting(lighting);
			view->mEnableGlobalBlend(blend);
			view->mSetCullMode(cull);
			view->mSetShadeMode(shade);
			view->mSetCameraMtx(gMatrix_0092f5b8);
		}
	}
}
