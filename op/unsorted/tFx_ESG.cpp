#include "unsorted/tFx_Base.h"

void fn_004f094f();
float fn_004dda6f(int aValue);
float fn_004dda7b();
extern float g_0092f61c;	// HYPOTHESIS: the effects' clock

#include "unsorted/tFx_ESG.h"
















// The class was a stand-in with its own slots; empty lines keep the line numbers.









// FUNCTION: STARFLEETOP 0x004f0960
tFx_ESG::tFx_ESG(float a, int b)
{
	fn_004f094f();
	field_34 = 1.0f - fn_004dda7b() / (fn_004dda6f(b) + fn_004dda7b());
	field_0e = 1;
	field_10 = a;
	field_20 = g_0092f61c;
}

// FUNCTION: STARFLEETOP 0x004f09d3
void tFx_ESG::vfunction12(const tPoint3 &p, const tPoint3 &p2, float a)
{
	vfunction5();
	field_24 = p;
	field_14 = field_24;
	field_30 = a;
}

#include <math.h>
#include "unsorted/tApp3dBase.h"

extern "C" double fn_00737fa4(double);    // HYPOTHESIS: cos
extern int g_0092f604;
extern tMatrix gMatrix_00933ab0;
extern float g_00933aa0;
extern float g_00933aa4;
extern float g_00933aa8;
extern float g_00933b00[16][4];
extern const float g_007aa120;

// HYPOTHESIS: one revolution is twice the segment angle in radians.
static inline double SectorAngle(float index)
{
	double half = index * g_00933aa8 * 3.14159265359;
	return half + half;
}

// HYPOTHESIS: the slots are tView3D's. Draw eight sectors in each
// quadrant, using the same texture coordinates for each reflection.
// FUNCTION: STARFLEETOP 0x004f0f3d
void tFx_ESG::vfunction2(void *a)
{
	tView3D *view = (tView3D *)a;
	if (!view || field_30 < field_34)
		return;
	int size = (int)field_10;
	if (size <= 0)
		return;
	tMatrix camera = view->mGetCameraMtx();
	view->mSetModelMtx(gMatrix_00933ab0);

	float t = g_0092f61c * (5.0f / 3.0f);
	t -= (int)t;
	int frame = (int)(t < 1.0f ? t * 16.0f : 15.0f);
	float r = g_0092f61c * (1.0f / 48.0f);
	r -= (int)r;
	float angle = (float)(-r * 3.14159265359);
	unsigned char blend = view->mEnableGlobalBlend(1);
	unsigned int shade = view->mSetShadeMode(3);
	unsigned int cull = view->mSetCullMode(0);

	float x = field_14.x;
	float y = field_14.y;
	tMatrix model;
	model.mIdentity();
	model.mTranslate(x, y, 0.0f);
	model.mRotZRadians(angle);
	view->mSetModelMtx(model);
	view->mPrimitiveTexID(g_0092f604);
	view->mVtxColor(1.0f, 1.0f, 1.0f);
	view->mBeginPrimitive((ePrimitiveType)7);
	float radius = (float)size;
	for (int i = 0; i < 8; ++i)
	{
		float s0 = (float)sin(SectorAngle((float)i));
		float c0 = (float)fn_00737fa4(SectorAngle((float)i));
		float s1 = (float)sin(SectorAngle((float)(i + 1)));
		float c1 = (float)fn_00737fa4(SectorAngle((float)(i + 1)));

		view->mVtxTexCoord(g_00933b00[frame][0] - g_00933aa4 * s0, g_00933b00[frame][1] + g_00933aa4 * c0);
		view->mVtxCoord(radius * s0, radius * c0, 0.0f);
		view->mVtxTexCoord(g_00933b00[frame][0] - g_00933aa4 * s1, g_00933b00[frame][1] + g_00933aa4 * c1);
		view->mVtxCoord(radius * s1, radius * c1, 0.0f);
		view->mVtxTexCoord(g_00933b00[frame][0] - g_00933aa0 * s1, g_00933b00[frame][1] + g_00933aa0 * c1);
		view->mVtxCoord((radius - g_007aa120) * s1, (radius - g_007aa120) * c1, 0.0f);
		view->mVtxTexCoord(g_00933b00[frame][0] - g_00933aa0 * s0, g_00933b00[frame][1] + g_00933aa0 * c0);
		view->mVtxCoord((radius - g_007aa120) * s0, (radius - g_007aa120) * c0, 0.0f);

		view->mVtxTexCoord(g_00933b00[frame][0] - g_00933aa4 * s0, g_00933b00[frame][1] + g_00933aa4 * c0);
		view->mVtxCoord(-(radius * s0), radius * c0, 0.0f);
		view->mVtxTexCoord(g_00933b00[frame][0] - g_00933aa4 * s1, g_00933b00[frame][1] + g_00933aa4 * c1);
		view->mVtxCoord(-(radius * s1), radius * c1, 0.0f);
		view->mVtxTexCoord(g_00933b00[frame][0] - g_00933aa0 * s1, g_00933b00[frame][1] + g_00933aa0 * c1);
		view->mVtxCoord(-((radius - g_007aa120) * s1), (radius - g_007aa120) * c1, 0.0f);
		view->mVtxTexCoord(g_00933b00[frame][0] - g_00933aa0 * s0, g_00933b00[frame][1] + g_00933aa0 * c0);
		view->mVtxCoord(-((radius - g_007aa120) * s0), (radius - g_007aa120) * c0, 0.0f);

		view->mVtxTexCoord(g_00933b00[frame][0] - g_00933aa4 * s0, g_00933b00[frame][1] + g_00933aa4 * c0);
		view->mVtxCoord(-(radius * s0), -(radius * c0), 0.0f);
		view->mVtxTexCoord(g_00933b00[frame][0] - g_00933aa4 * s1, g_00933b00[frame][1] + g_00933aa4 * c1);
		view->mVtxCoord(-(radius * s1), -(radius * c1), 0.0f);
		view->mVtxTexCoord(g_00933b00[frame][0] - g_00933aa0 * s1, g_00933b00[frame][1] + g_00933aa0 * c1);
		view->mVtxCoord(-((radius - g_007aa120) * s1), -((radius - g_007aa120) * c1), 0.0f);
		view->mVtxTexCoord(g_00933b00[frame][0] - g_00933aa0 * s0, g_00933b00[frame][1] + g_00933aa0 * c0);
		view->mVtxCoord(-((radius - g_007aa120) * s0), -((radius - g_007aa120) * c0), 0.0f);

		view->mVtxTexCoord(g_00933b00[frame][0] - g_00933aa4 * s0, g_00933b00[frame][1] + g_00933aa4 * c0);
		view->mVtxCoord(radius * s0, -(radius * c0), 0.0f);
		view->mVtxTexCoord(g_00933b00[frame][0] - g_00933aa4 * s1, g_00933b00[frame][1] + g_00933aa4 * c1);
		view->mVtxCoord(radius * s1, -(radius * c1), 0.0f);
		view->mVtxTexCoord(g_00933b00[frame][0] - g_00933aa0 * s1, g_00933b00[frame][1] + g_00933aa0 * c1);
		view->mVtxCoord((radius - g_007aa120) * s1, -((radius - g_007aa120) * c1), 0.0f);
		view->mVtxTexCoord(g_00933b00[frame][0] - g_00933aa0 * s0, g_00933b00[frame][1] + g_00933aa0 * c0);
		view->mVtxCoord((radius - g_007aa120) * s0, -((radius - g_007aa120) * c0), 0.0f);
	}
	view->mEndPrimitive();
	view->mEnableGlobalBlend(blend);
	view->mSetCullMode(cull);
	view->mSetShadeMode(shade);
	view->mSetCameraMtx(camera);
}
