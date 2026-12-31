// Unit:      unsorted/tFx_Explosion.cpp

#include "unsorted/tFx_Base.h"
#include "unsorted/tFx_Explosion.h"
// The class is in the header; empty lines keep the line numbers.













// The class was a stand-in with its own slots; empty lines keep the line numbers.

#include <stdlib.h>
#include "Tiger/tvectormath.h"

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global; 0x004bd431 is its destructor wrapper.
// FUNCTION: STARFLEETOP 0x004f29be
void fn_004f29be()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: an identity matrix (the name other units use).
// FUNCTION: STARFLEETOP 0x004f29cf
tMatrix gMatrix_009340e0;

// FUNCTION: STARFLEETOP 0x004f29e1
tFx_Explosion::tFx_Explosion()
{
	field_0e = 1;
	field_10 = 1.0f;
	field_20.x = 0.0f;
	field_20.y = 0.0f;
	field_20.z = 0.0f;
	field_2c = 0.0f;
}

// FUNCTION: STARFLEETOP 0x004f2a10
void tFx_Explosion::vfunction12(const tPoint3 &aPoint, const tPoint3 &anotherPoint, float a)
{
	vfunction5();
	field_20 = aPoint;
	field_2c = a;
	field_14 = field_20;
}

#include "unsorted/tApp3dBase.h"

extern long g_0092f608;		// a texture id (the view's mPrimitiveTexID takes it)
extern tMatrix gMatrix_0092f5b8;
extern tMatrix gMatrix_009340e0;

// The texture holds sixteen frames, four to a row.
// FUNCTION: STARFLEETOP 0x004f2a4a
void tFx_Explosion::fn_004f2a4a(tView3D *view)
{
	float round = field_2c * 15.0f + 12582912.0f;
	int frame = *(short *)&round;
	if (frame < 0)
		frame = 0;
	else if (frame > 15)
		frame = 15;

	unsigned int cell = frame;
	tPoint2 uv;
	uv.u = (cell & 3) * 0.25f;
	uv.v = (3 - (cell >> 2)) * 0.25f;

	view->mVtxColor(1.0f, 1.0f, 1.0f);
	view->mSetCameraMtx(gMatrix_009340e0);
	view->mSetModelMtx(gMatrix_009340e0);

	tPoint3 pos;
	gMatrix_0092f5b8.mTransform(pos, field_20);
	view->mPrimitiveTexID(g_0092f608);
	if (view->mBeginPrimitive((ePrimitiveType)7))
	{
		tPoint3 corner(pos.x - 1.0f, pos.y + 1.0f, pos.z);
		tPoint3 a(corner);
		corner.y = pos.y - 1.0f;
		tPoint3 b(corner);
		corner.x = pos.x + 1.0f;
		tPoint3 c(corner);
		corner.y = pos.y + 1.0f;
		tPoint3 d(corner);
		view->mVtxTexCoord(uv.u, uv.v);
		view->mVtxCoord(a);
		view->mVtxTexCoord(uv.u, uv.v + 0.25f);
		view->mVtxCoord(b);
		view->mVtxTexCoord(uv.u + 0.25f, uv.v + 0.25f);
		view->mVtxCoord(c);
		view->mVtxTexCoord(uv.u + 0.25f, uv.v);
		view->mVtxCoord(d);
		view->mEndPrimitive();
	}
	view->mSetCameraMtx(gMatrix_0092f5b8);
}

// FUNCTION: STARFLEETOP 0x004f2c50
void tFx_Explosion::vfunction2(void *a)
{
	tView3D *view = (tView3D *)a;	// HYPOTHESIS: the argument is the 3D view (the slots called are tView3D's)

	if (vfunction6())
	{
		unsigned char blend = view->mEnableGlobalBlend(1);
		unsigned int shade = view->mSetShadeMode(3);
		unsigned int cull = view->mSetCullMode(0);
		fn_004f2a4a(view);
		view->mEnableGlobalBlend(blend);
		view->mSetCullMode(cull);
		view->mSetShadeMode(shade);
	}
}
