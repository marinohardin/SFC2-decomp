// Unit:      unsorted/tFx_Hypermass.cpp
// Functions: 0x004f81e2 to 0x004f82c6, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tFx_Hypermass.h"

// FUNCTION: STARFLEETOP 0x004f81e2
tFx_Hypermass::tFx_Hypermass()
{
	field_0e = 1;
	fn_004f819c();
	field_20.mSet(0.0f, 0.0f, 0.0f);
	field_2c.mSet(0.0f, 0.0f, 0.0f);
	field_38 = 0.0f;
}

// FUNCTION: STARFLEETOP 0x004f823d
void tFx_Hypermass::vfunction12(const tPoint3 &p, const tPoint3 &p2, float a)
{
	vfunction5();
	field_20 = p;
	field_2c = p2;
	field_38 = a;
	// The difference is computed and never used (the original's call stays in the bytes).
	tPoint3 d = field_2c - field_20;
	field_14 = field_20 + tPoint3(0.0f, 0.0f, -32.0f);
	field_10 = 32.0f;
}

#include "unsorted/tApp3dBase.h"
#include "unsorted/tHypermass.h"

extern tMatrix gMatrix_0092f5b8;
extern tMatrix gMatrix_00946168;
extern long g_00857c14;
extern long g_00857c18;
extern tHypermass<36> g_00934878;
extern tHypermass<32> g_00939998;
extern tHypermass<28> g_0093d9b8;
extern tHypermass<24> g_00940ad8;
extern tHypermass<20> g_00942ef8;
extern tHypermass<16> g_00944818;
extern tHypermass<12> g_00945838;

// FUNCTION: STARFLEETOP 0x004f82c6
void tFx_Hypermass::vfunction2(void *a)
{
	tView3D *view = (tView3D *)a;	// HYPOTHESIS: the argument is the 3D view (the slots called are tView3D's)

	if (vfunction6())
	{
		view->mSetCameraMtx(gMatrix_0092f5b8);
		view->mSetModelMtx(gMatrix_00946168);
		unsigned char canBlend = view->mGetCaps() & 0x20;
		unsigned char blend = view->mEnableGlobalBlend(canBlend);
		unsigned int shade = view->mSetShadeMode(5);
		unsigned int cull = view->mSetCullMode(1);
		unsigned char lighting = view->mEnableLighting(1);

		tMatrix model;
		model.mIdentity();
		model.mTranslate(field_20.x, field_20.y, field_20.z);
		view->mSetModelMtx(model);
		view->mPrimitiveTexID(canBlend ? g_00857c14 : g_00857c18);

		tPoint3 pos = field_20;
		gMatrix_0092f5b8.mTransform(pos);
		float distance = pos * pos;
		float scale = canBlend ? 1.0f : 0.25f;
		// HYPOTHESIS: the grids' draw routine takes the view (its parameter is declared int *).
		if (distance < scale * 5625.0f)
			g_00934878.vfunction1((int *)view);
		else if (distance < scale * 22500.0f)
			g_00939998.vfunction1((int *)view);
		else if (distance < scale * 50625.0f)
			g_0093d9b8.vfunction1((int *)view);
		else if (distance < scale * 90000.0f)
			g_00940ad8.vfunction1((int *)view);
		else if (distance < scale * 202500.0f)
			g_00942ef8.vfunction1((int *)view);
		else if (distance < scale * 562500.0f)
			g_00944818.vfunction1((int *)view);
		else if (distance < scale * 2560000.0f)
			g_00945838.vfunction1((int *)view);

		view->mEnableLighting(lighting);
		view->mEnableGlobalBlend(blend);
		view->mSetCullMode(cull);
		view->mSetShadeMode(shade);
		view->mSetCameraMtx(gMatrix_0092f5b8);
		view->mSetModelMtx(gMatrix_00946168);
	}
}
