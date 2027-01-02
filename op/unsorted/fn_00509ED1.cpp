// Unit:      unsorted/fn_00509ED1.cpp
// Functions: 0x00509ed1 to 0x00509f99, 2 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include <math.h>
#include <stdlib.h>

#define tvectormath_all_members	// mInverseTransform(tPoint3 &)
#include "Tiger/tvectormath.h"
#include "unsorted/fn_0050a25d_objg00967c68.h"
#include "unsorted/tApp3dBase.h"	// tView3D

float frand();

extern float g_00968cd4;	// HYPOTHESIS: one over the depth range, the fade per unit of depth
extern float g_00968cd8;	// HYPOTHESIS: the farthest depth of a speck
extern double g_00968ce0;	// HYPOTHESIS: the slope of the view's edge
extern tMatrix gMatrix_00968cf0;	// HYPOTHESIS: an identity matrix

// The destructor the atexit stubs of the library's statics register: it only returns.
void fn_004bd431();

extern const float g_007aadd8;
extern const double g_007aadd0;
extern const float g_007aaddc;
extern const float g_007aade0;
extern const double gObject_007a13a8;	// 1 / 180
extern const double gObject_007977c8;	// 0.5

// HYPOTHESIS: the atexit registration of a library static's exit destructor; which static
// is not known.
// FUNCTION: STARFLEETOP 0x00509e40
void fn_00509e40()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: a global matrix at 0x00968cf0; its name is not known.
// FUNCTION: STARFLEETOP 0x00509e51
tMatrix gMatrix_00968cf0;

// HYPOTHESIS: half of an angle given in degrees, in radians; its name is not known.
// FUNCTION: STARFLEETOP 0x00509e68
double g_00968ce8 = g_007aadd8 * gObject_007977c8 * gObject_007a13a8 * g_007aadd0;

// MATCH-ONLY: the initial value is a macro because the manifest tool reads a global's definition
// only when its line holds no parenthesis.
#define g_00968ce0_VALUE tan(g_00968ce8)
// HYPOTHESIS: the slope of the view's edge, the tangent of the angle above.
// FUNCTION: STARFLEETOP 0x00509e8c
double g_00968ce0 = g_00968ce0_VALUE;

// HYPOTHESIS: the farthest depth of a speck.
// FUNCTION: STARFLEETOP 0x00509eaa
float g_00968cd8 = g_007aaddc + g_007aade0;

// HYPOTHESIS: one over the depth range, the fade per unit of depth.
// FUNCTION: STARFLEETOP 0x00509ec2
float g_00968cd4 = 1.0f / g_007aade0;

// Places every speck at random in the view, once.
// FUNCTION: STARFLEETOP 0x00509ed1
void fn_0050a25d_objg00967c68::fn_00509ed1(tView3D *view)
{
	if (!field_1068) {
		field_1068 = true;
		int width, height, x, y;
		view->mGetViewport(&width, &height, &x, &y);
		float aspect = (float)width / height;
		const tMatrix &camera = view->mGetCameraMtx();
		for (int i = 0; i < 350; i++) {
			float depth = frand() * 250.0f + 40.0f;
			float halfHeight = depth * g_00968ce0;
			float halfWidth = halfHeight * aspect;
			field_0[i] = tPoint3(frand() * halfWidth * 2.0f - halfWidth, frand() * halfHeight * 2.0f - halfHeight, -(g_00968cd8 - depth));
			camera.mInverseTransform(field_0[i]);
		}
	}
}

// Draws the specks as points that fade with depth; one that left the view is placed again.
// HYPOTHESIS: two instructions differ: the original loads the aspect and multiplies it by the
// widened depth, this build loads the widened depth and multiplies it by the aspect.
// Tried: the widened depth in a local set inside the condition (36%), the two limits in locals as
// well (28%), the widened depth from an inline function (29%; with (double)aspect, the same 99.49%).
// Also worse: plain depth * 1.4f (28.5%, a float constant); no (float) around the widened depth, or
// an inline function that returns it as a double (the compiler moves the 1.4 behind the slope);
// (float)(aspect * widened depth) without (double) (28.5%, the product replaces the widened depth).
// FUNCTION: STARFLEETOP 0x00509f99
void fn_0050a25d_objg00967c68::fn_00509f99(tView3D *view)
{

	if (!field_1068)
		fn_00509ed1(view);
	unsigned char depthTest = (unsigned char)((view->mGetCaps() >> 4) & 1);
	if (depthTest)
		view->mEnableZWrite(0);
	else
		view->mEnableZWriteAndTest(0);
	unsigned char blend = view->mEnableGlobalBlend(1);
	unsigned int cull = view->mSetCullMode(0);
	unsigned int shade = view->mSetShadeMode(3);
	tMatrix camera = view->mGetCameraMtx();
	view->mSetCameraMtx(gMatrix_00968cf0);
	view->mSetModelMtx(gMatrix_00968cf0);
	int width, height, x, y;
	view->mGetViewport(&width, &height, &x, &y);
	float aspect = (float)width / height;
	view->mPrimitiveTexID(0);
	if (view->mBeginPrimitive((ePrimitiveType)0)) {
		for (int i = 0; i < 350; i++) {
			tPoint3 point;
			camera.mTransform(point, field_0[i]);
			float depth = -point.z;
			if (depth > g_00968cd8 || depth < 40.0f
				|| point.y > (float)(depth * (double)1.4f) * g_00968ce0 || -((float)(depth * (double)1.4f) * g_00968ce0) > point.y
				|| point.x > (double)aspect * (float)(depth * (double)1.4f) * g_00968ce0 || -((double)aspect * (float)(depth * (double)1.4f) * g_00968ce0) > point.x) {
				float newDepth = frand() * 250.0f + 40.0f;
				float halfHeight = newDepth * g_00968ce0;
				float halfWidth = halfHeight * aspect;
				field_0[i] = tPoint3(frand() * halfWidth * 2.0f - halfWidth, frand() * halfHeight * 2.0f - halfHeight, -(g_00968cd8 - newDepth));
				camera.mInverseTransform(field_0[i]);
			}
			float fade = 1.0f - (depth - 40.0f) * g_00968cd4;
			if (fade < 0.0f)
				fade = 0.0f;
			else if (fade > 1.0f)
				fade = 1.0f;
			view->mVtxColor(fade, fade, fade);
			view->mVtxCoord(point);
		}
		view->mEndPrimitive();
	}
	view->mSetCameraMtx(camera);
	view->mSetShadeMode(shade);
	view->mSetCullMode(cull);
	view->mEnableGlobalBlend(blend);
	if (depthTest)
		view->mEnableZWrite(1);
	else
		view->mEnableZWriteAndTest(1);
}
