#define tvectormath_all_members	// for tPoint3::operator/ and tMatrix::mMult
#include <malloc.h>
#include <math.h>
#include <stdlib.h>
#include "Tiger/tvectormath.h"
#include "unsorted/tApp3dBase.h"	// tView3D

class fn_0040ca18_viewer;	// HYPOTHESIS: the callers' name for the view; used as a tView3D here

extern tMatrix g_0092f5b8;	// HYPOTHESIS: the camera matrix
extern tMatrix g_00967b78;	// HYPOTHESIS: an identity matrix

void fn_005096a9(tPoint2 *p);

// HYPOTHESIS: a position and a colour (one vertex of the strip below); the original class is not
// known.
struct fn_005096fb_Box
{
	tPoint3	m00;
	tPoint3	m0c;

	void fn_005096fb(float a, float b, float c, const tPoint3 *p);
};

// HYPOTHESIS: an inline helper that sends one vertex to the view (its real name is not known); the
// registers of the loop below come out as the original's only through it.
// MATCH-ONLY: __forceinline, since a plain inline member with this body stays a call.
static __forceinline void drawVertex(tView3D *view, const fn_005096fb_Box &vertex)
{
	view->mVtxColor(vertex.m0c.x, vertex.m0c.y, vertex.m0c.z);
	view->mVtxCoord(vertex.m00.x, vertex.m00.y, vertex.m00.z);
}

// The destructor the atexit stubs of the library's statics register: it only returns.
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a library static's exit destructor; which static
// is not known.
// FUNCTION: STARFLEETOP 0x005090a4
void fn_005090a4()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: a global matrix at 0x00967b78; its name is not known.
// FUNCTION: STARFLEETOP 0x005090b5
tMatrix g_00967b78;

// Draws a line of points as a strip two quads wide, facing the camera: bright along the middle and
// a tenth of that at both edges. Width, colour and brightness run from the first point to the last.
// HYPOTHESIS: every byte agrees; only the name of the callee at 0x007363f0 differs. _alloca calls
// it as __alloca_probe, the symbol table has the runtime's other name for the address, __chkstk.
// FUNCTION: STARFLEETOP 0x005090c7
void fn_005090c7(fn_0040ca18_viewer *param_1, tMatrix *param_2, tPoint3 *param_3, int param_4, float param_5, float param_6, float param_7, float param_8, tPoint3 *param_9, tPoint3 *param_10)
{
	if (param_4 < 2)
		return;

	tView3D *view = (tView3D *)param_1;
	unsigned int cull = view->mSetCullMode(0);
	unsigned int shade = view->mSetShadeMode(5);
	unsigned char blend = view->mEnableGlobalBlend(1);
	view->mSetCameraMtx(g_00967b78);
	view->mSetModelMtx(g_00967b78);

	float width = param_5;
	int last = param_4 - 1;
	float steps = (float)last;
	float widthStep = (param_6 - param_5) / steps;
	tPoint3 color = *param_9;
	tPoint3 colorStep = (*param_10 - *param_9) / steps;
	float bright = param_7;
	float brightStep = (param_8 - param_7) / steps;

	tPoint3 *points = (tPoint3 *)_alloca(param_4 * sizeof(tPoint3));
	tMatrix matrix;
	g_0092f5b8.mMult(matrix, *param_2);
	int i;
	for (i = 0; i < param_4; i++)
		matrix.mTransform(points[i], param_3[i]);

	tPoint2 normal;
	normal.x = -(points[1].y - points[0].y);
	normal.y = points[1].x - points[0].x;
	fn_005096a9(&normal);

	tPoint3 inner = color * param_7;
	tPoint3 outer = inner * 0.1f;

	fn_005096fb_Box first[3];
	fn_005096fb_Box second[3];
	fn_005096fb_Box *current = first;
	int useSecond = 1;
	first[0].fn_005096fb(points[0].x + normal.x * param_5, points[0].y + normal.y * param_5, points[0].z, &outer);
	first[1].fn_005096fb(points[0].x, points[0].y, points[0].z, &inner);
	first[2].fn_005096fb(points[0].x - normal.x * param_5, points[0].y - normal.y * param_5, points[0].z, &outer);

	view->mPrimitiveTexID(0);
	view->mBeginPrimitive((ePrimitiveType)7);
	for (i = 1; i < param_4; i++) {
		width += widthStep;
		color += colorStep;
		bright += brightStep;

		tPoint2 side;
		if (i == last) {
			side = normal;
		} else {
			tPoint2 next;
			next.x = -(points[i + 1].y - points[i].y);
			next.y = points[i + 1].x - points[i].x;
			fn_005096a9(&next);
			side.x = next.x + normal.x;
			side.y = next.y + normal.y;
			fn_005096a9(&side);
			normal = next;
		}

		inner = color * bright;
		outer = inner * 0.1f;

		fn_005096fb_Box *previous = current;
		current = useSecond ? second : first;
		useSecond ^= 1;
		current[0].fn_005096fb(points[i].x + side.x * width, points[i].y + side.y * width, points[i].z, &outer);
		current[1].fn_005096fb(points[i].x, points[i].y, points[i].z, &inner);
		current[2].fn_005096fb(points[i].x - side.x * width, points[i].y - side.y * width, points[i].z, &outer);

		drawVertex(view, current[0]);
		drawVertex(view, current[1]);
		drawVertex(view, previous[1]);
		drawVertex(view, previous[0]);

		drawVertex(view, current[1]);
		drawVertex(view, current[2]);
		drawVertex(view, previous[2]);
		drawVertex(view, previous[1]);
	}
	view->mEndPrimitive();

	view->mSetCameraMtx(g_0092f5b8);
	view->mEnableGlobalBlend(blend);
	view->mSetShadeMode(shade);
	view->mSetCullMode(cull);
}

// Normalizes a 2D vector; a short one becomes (1, 0). The casts matter: with *= the compiler pops
// the scale off the floating-point stack only after it restores esi.
// FUNCTION: STARFLEETOP 0x005096a9
void fn_005096a9(tPoint2 *p)
{
	double length = sqrt(p->x * p->x + p->y * p->y);
	if (length > 1e-8f) {
		double scale = 1.0 / length;
		p->x = (float)(p->x * scale);
		p->y = (float)(p->y * scale);
	} else {
		p->x = 1.0f;
		p->y = 0.0f;
	}
}

// FUNCTION: STARFLEETOP 0x005096fb
void fn_005096fb_Box::fn_005096fb(float a, float b, float c, const tPoint3 *p)
{
	m00.mSet(a, b, c);
	m0c = *p;
}
