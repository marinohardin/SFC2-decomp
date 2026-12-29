// Unit:      unsorted/tFx_Tractor.cpp
// Functions: 0x00507020 to 0x005070fe, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include <math.h>
#include "unsorted/tFx_Tractor.h"
#include "unsorted/tApp3dBase.h"

extern float g_0092f61c;	// HYPOTHESIS: the effects' clock
// MATCH-ONLY: throw() keeps the constructor without an exception frame, as in the original.
void fn_00507018() throw();

// FUNCTION: STARFLEETOP 0x00507020
tFx_Tractor::tFx_Tractor()
{
	field_0e = 1;
	fn_00507018();
	field_20 = g_0092f61c;
	field_24.mSet(0.0f, 0.0f, 0.0f);
	field_30.mSet(0.0f, 0.0f, 0.0f);
	field_3c = 0.0f;
}

// FUNCTION: STARFLEETOP 0x00507066
void tFx_Tractor::vfunction12(const tPoint3 &p, const tPoint3 &p2, float a)
{
	vfunction5();
	field_24 = p;
	field_30 = p2;
	field_3c = a;
	tPoint3 d = field_30 - field_24;
	field_10 = d.mLength() * 0.5f;
	field_14 = (field_24 + field_30) * 0.5f;
}

extern tMatrix gMatrix_0092f5b8;
extern tMatrix gMatrix_00967998;	// HYPOTHESIS: an identity matrix
extern int gObject_0092f600;	// HYPOTHESIS: the rings' texture handle
extern tPoint3 g_00967988;	// HYPOTHESIS: the beam's bright colour
extern tPoint2 g_009679e0[2];	// HYPOTHESIS: the texture's two corners
extern const float g_007aac28;	// half the size of the ring at the beam's start
extern const float g_007aac2c;	// half the size of the ring at the beam's end
extern const float g_007aac30;	// HYPOTHESIS: how many steps the rings move in a second

// Draws the beam between the two points: four sides that widen to the far end with a cap at the
// near one, then twelve textured rings that move along it.
// FUNCTION: STARFLEETOP 0x005070fe
void tFx_Tractor::vfunction2(void *a)
{
	tView3D *view = (tView3D *)a;	// HYPOTHESIS: the argument is the 3D view (the slots called are tView3D's)

	if (vfunction6())
	{
		view->mSetCameraMtx(gMatrix_0092f5b8);
		view->mSetModelMtx(gMatrix_00967998);

		tPoint3 dir = field_30 - field_24;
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
			model.mPostTranslate(field_24.x, field_24.y, field_24.z);
			view->mSetModelMtx(model);

			unsigned char blend = view->mEnableGlobalBlend(1);
			unsigned int shade = view->mSetShadeMode(5);
			unsigned int cull = view->mSetCullMode(0);
			unsigned char lighting = view->mEnableLighting(1);

			float time = g_0092f61c - field_20;

			tPoint3 corner[8];
			corner[0].mSet(-0.25f * g_007aac28, -0.25f * g_007aac28, 0.0f);
			corner[1].mSet(0.25f * g_007aac28, -0.25f * g_007aac28, 0.0f);
			corner[2].mSet(0.25f * g_007aac28, 0.25f * g_007aac28, 0.0f);
			corner[3].mSet(-0.25f * g_007aac28, 0.25f * g_007aac28, 0.0f);
			corner[4].mSet(-0.25f * g_007aac2c, -0.25f * g_007aac2c, length);
			corner[5].mSet(0.25f * g_007aac2c, -0.25f * g_007aac2c, length);
			corner[6].mSet(0.25f * g_007aac2c, 0.25f * g_007aac2c, length);
			corner[7].mSet(-0.25f * g_007aac2c, 0.25f * g_007aac2c, length);

			view->mPrimitiveTexID(0);
			view->mSetCullMode(1);
			view->mBeginPrimitive((ePrimitiveType)7);

			view->mVtxColor(g_00967988.x, g_00967988.y, g_00967988.z);
			view->mVtxCoord(corner[1]);
			view->mVtxCoord(corner[0]);
			view->mVtxColor(0.0f, 0.0f, 0.0f);
			view->mVtxCoord(corner[4]);
			view->mVtxCoord(corner[5]);

			view->mVtxColor(g_00967988.x, g_00967988.y, g_00967988.z);
			view->mVtxCoord(corner[3]);
			view->mVtxCoord(corner[2]);
			view->mVtxColor(0.0f, 0.0f, 0.0f);
			view->mVtxCoord(corner[6]);
			view->mVtxCoord(corner[7]);

			view->mVtxColor(g_00967988.x, g_00967988.y, g_00967988.z);
			view->mVtxCoord(corner[2]);
			view->mVtxCoord(corner[1]);
			view->mVtxColor(0.0f, 0.0f, 0.0f);
			view->mVtxCoord(corner[5]);
			view->mVtxCoord(corner[6]);

			view->mVtxColor(g_00967988.x, g_00967988.y, g_00967988.z);
			view->mVtxCoord(corner[0]);
			view->mVtxCoord(corner[3]);
			view->mVtxColor(0.0f, 0.0f, 0.0f);
			view->mVtxCoord(corner[7]);
			view->mVtxCoord(corner[4]);

			view->mVtxColor(g_00967988.x, g_00967988.y, g_00967988.z);
			view->mVtxCoord(corner[0]);
			view->mVtxCoord(corner[1]);
			view->mVtxCoord(corner[2]);
			view->mVtxCoord(corner[3]);
			view->mEndPrimitive();

			view->mSetCullMode(0);
			view->mPrimitiveTexID(gObject_0092f600);

			float spread = g_007aac2c - g_007aac28;
			int rings = 12;
			float step = length * (1.0f / rings);
			for (int i = 0; i < rings; i++)
			{
				float t = i * (1.0f / 12.0f);
				view->mBeginPrimitive((ePrimitiveType)7);
				float size = t * spread + g_007aac28;
				float phase = time * g_007aac30;
				float z = (phase - (int)phase) * step + t * length;
				float tilt = 0.1f;
				if (!(i & 1))
					tilt = -0.1f;
				float bright = 1.0f - z / length;
				view->mVtxColor(bright, bright, bright);
				view->mVtxTexCoord(g_009679e0[0].x, g_009679e0[0].y);
				view->mVtxCoord(-size, -size, z + tilt);
				view->mVtxTexCoord(g_009679e0[1].x, g_009679e0[0].y);
				view->mVtxCoord(size, -size, z + tilt);
				view->mVtxTexCoord(g_009679e0[1].x, g_009679e0[1].y);
				view->mVtxCoord(size, size, z - tilt);
				view->mVtxTexCoord(g_009679e0[0].x, g_009679e0[1].y);
				view->mVtxCoord(-size, size, z - tilt);
				view->mEndPrimitive();
			}

			view->mEnableLighting(lighting);
			view->mEnableGlobalBlend(blend);
			view->mSetCullMode(cull);
			view->mSetShadeMode(shade);
			view->mSetCameraMtx(gMatrix_0092f5b8);
		}
	}
}
