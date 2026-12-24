#include <math.h>
#include "unsorted/tFx_PPDPulse.h"
#include "unsorted/tApp3dBase.h"

void fn_00503354();
extern double g_0090bef0;

// FUNCTION: STARFLEETOP 0x00503474
tFx_PPDPulse::tFx_PPDPulse()
{
	field_0e = 1;
	fn_00503354();
	double now = g_0090bef0;
	field_20 = now;
	field_28.mSet(0.0f, 0.0f, 0.0f);
	field_34.mSet(0.0f, 0.0f, 0.0f);
	field_40 = 0.0f;
}

// FUNCTION: STARFLEETOP 0x005034d8
void tFx_PPDPulse::vfunction12(const tPoint3 &p, const tPoint3 &p2, float a)
{
	vfunction5();
	field_28 = p;
	field_34 = p2;
	field_40 = a;
	tPoint3 d = field_34 - field_28;
	field_10 = d.mLength() * 0.5f;
	field_14 = (field_28 + field_34) * 0.5f;
}

extern tMatrix gMatrix_0092f5b8;
extern tMatrix gMatrix_009672f0;

// FUNCTION: STARFLEETOP 0x00503570
void tFx_PPDPulse::vfunction2(void *a)
{
	tView3D *view = (tView3D *)a;	// HYPOTHESIS: the argument is the 3D view (the slots called are tView3D's)

	if (vfunction6())
	{
		view->mSetCameraMtx(gMatrix_0092f5b8);
		view->mSetModelMtx(gMatrix_009672f0);

		tPoint3 dir = field_34 - field_28;
		float length = sqrt(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
		if (length != 0.0f)
		{
			dir.x /= length;
			dir.y /= length;
			dir.z /= length;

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
			model.mPostTranslate(field_28.x, field_28.y, field_28.z);
			view->mSetModelMtx(model);

			field_44 = (float)(0.5 - fabs(0.5f - field_40));

			unsigned char blend = view->mEnableGlobalBlend(1);
			unsigned int shade = view->mSetShadeMode(5);
			unsigned int cull = view->mSetCullMode(0);
			unsigned char lighting = view->mEnableLighting(1);

			vfunction16(view, length);
			vfunction17(view, length);

			view->mEnableLighting(lighting);
			view->mEnableGlobalBlend(blend);
			view->mSetCullMode(cull);
			view->mSetShadeMode(shade);
			view->mSetCameraMtx(gMatrix_0092f5b8);
		}
	}
}
