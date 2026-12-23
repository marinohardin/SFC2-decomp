// Unit:      unsorted/tFx_HellboreBlast.cpp
// Functions: 0x004f77fe to 0x004f7d32, 9 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tFx_HellboreBlast.h"
#include "unsorted/tApp3dBase.h"
#include <math.h>

extern "C" double fn_00737fa4(double);	// HYPOTHESIS: the C library's cos

extern tMatrix gMatrix_0092f5b8;
extern int g_0092f60c;	// a texture id (the view's mPrimitiveTexID takes it)

// HYPOTHESIS: the two points are a place and a direction.
void fn_004f6fe9(const tMatrix &camera, tView3D *view, tPoint3 position, tPoint3 direction);

// FUNCTION: STARFLEETOP 0x004f798e
void tFx_HellboreBlast::fn_004f798e(tView3D *view, float angle, float t)
{
	float radius = fn_00737fa4(t * kPi) * field_44;
	float offset = t * field_44 * 2;

	tMatrix matrix;
	matrix.mIdentity();
	matrix.mRotZRadians(angle);
	matrix.mTranslate(field_44 - offset, 0.0f, 0.0f);
	matrix.mPostTranslate(field_34.x, field_34.y, field_34.z);

	tMatrix centre;
	centre.mIdentity();
	centre.mForceTranslate(field_34.x, field_34.y, field_34.z);

	for (int i = 0; i < 12; i++)
	{
		double a = i * (1.0f / 12) * kPi * 2;
		float s = sin(a);
		float c = fn_00737fa4(a);
		tPoint3 position(0.0f, s * radius, c * radius);
		double b = t * kPi;
		float s2 = sin(b);
		tPoint3 direction(-fn_00737fa4(b), s2 * s, s2 * c);
		tPoint3 end = position + direction;
		matrix.mTransform(position);
		matrix.mTransform(end);
		direction = end - position;
		view->mPrimitiveTexID(g_0092f60c);
		fn_004f6fe9(gMatrix_0092f5b8, view, position, direction);
	}
}
