#define tvectormath_all_members	// MATCH-ONLY: 0x005374d0 calls mTransform3x3( out, in )
#include "unsorted/tETrait_PlasmaVent.h"
#include "unsorted/tETrait_Creator.h"
#include "unsorted/fn_0069B000.h"
#include "unsorted/fn_0053735b_Object.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tApp3dBase.h"
#include "Source/entity/entity_physical.h"

extern double g_00c7c150;	// HYPOTHESIS: the game clock
extern float g_007969c0;	// 5.0f
extern const char *g_0085aec4;	// HYPOTHESIS: the class name string pointer
extern tEntityMgr g_008e1060;
extern tMatrix g_00c32208;	// HYPOTHESIS: an identity matrix (set as both the camera and the model matrix)
extern long g_0092f5fc;

float fn_004baeb1(float x);

// HYPOTHESIS: the function at +0x1c88, which hands slot 2 the matrix of the entity
typedef tMatrix *(*fn_005376cc_Callback)(void *);

// FUNCTION: STARFLEETOP 0x005373f2
tETrait_PlasmaVent::tETrait_PlasmaVent() throw()
{
	for (int i = 0; i < 180; i++)
		field_10[i] = 0;
	field_1c30 = 0;
	field_1c34.mSet(0.0f, 0.0f, 1.0f);
	field_1c4c.mSet(0.0f, 0.0f, 0.0f);
	field_1c58 = 1.0f;
	field_1c68 = 0.1;
	double now = g_00c7c150;
	field_1c70 = now;
	field_1c78 = now;
	// MATCH-ONLY: the pointer keeps the two clears below after the clock's stores; with a plain
	// member VC6 moves them in front. The original may have an inline function here.
	double *last = &field_1c80;
	*last = now;
	field_1c88 = 0;
	field_1c8c = 0;
}

// FUNCTION: STARFLEETOP 0x005374a7
const char *tETrait_PlasmaVent::vfunction6()
{
	return g_0085aec4;
}

// The class's own destructor does nothing; the inlined tETrait::~tETrait leaves only the store
// of the base vftable (0x005374c9), which the deleting destructor (0x005374ad) calls.
// FUNCTION: STARFLEETOP 0x005374ad
// FUNCTION: STARFLEETOP 0x005374c9
tETrait_PlasmaVent::~tETrait_PlasmaVent()
{
}

// HYPOTHESIS: an inline function of the original: the first particle that is not in use, or 0.
static inline fn_0053735b_Object *fn_inline_005375f6(fn_0053735b_Object *particles)
{
	for (int i = 0; i < 180; i++, particles++)
	{
		if (particles->m18)
			return particles;
	}
	return 0;
}

// HYPOTHESIS: a constant (1/60) at its own address just before the class's vftable, not a pooled literal.
extern const double g_007b0660;

// HYPOTHESIS: the per-frame update: it ages the particles and starts a new one for each 1/60 of a
// second that passed. The code is complete; only the clock step differs. The original subtracts
// field_1c80 from now straight from the member and takes its address just for the store; VC6 shares
// that address here in every form tried (a plain store, a pointer, a reference, a class, volatile).
// FUNCTION: STARFLEETOP 0x005374d0
void tETrait_PlasmaVent::vfunction4()
{
	tMatrix *matrix;

	if (field_1c88)
	{
		matrix = ((fn_005376cc_Callback)field_1c88)(field_1c8c);
	}
	else
	{
		tPhysicalEntity *entity = (tPhysicalEntity *)g_008e1060.fn_00424a24((tEntity *)vfunction8());
		if (!entity)
			return;
		matrix = entity->vfunction28(false);
	}
	if (!matrix)
		return;

	tPoint3 &velocity = *(tPoint3 *)field_1c40;
	matrix->mTransform3x3(velocity, field_1c34);
	double now = g_00c7c150;
	double previous = field_1c80;
	double *last = &field_1c80;	// MATCH-ONLY: as in the constructor
	*last = now;
	double elapsed = now - previous;
	field_1c30 = 0;
	for (int i = 0; i < 180; i++)
	{
		if (!field_2e0[i].m18)
		{
			field_2e0[i].fn_00537399(elapsed, velocity);
			if (!field_2e0[i].m18)
				field_10[field_1c30++] = &field_2e0[i];
		}
	}

	field_1c60 = (now - field_1c70) * field_1c68;
	if (field_1c60 >= 1.0)
	{
		if (!field_1c30)
		{
			((tEntity *)vfunction8())->vfunction20((tObject_00410391_link *)this);
			vfunction2();
		}
		return;
	}

	// MATCH-ONLY: the literal is added to the member, the constant is loaded before time: each form
	// gives the original's order of loading in its place only.
	for (double time = field_1c78 + 1.0 / 60.0; time <= now; time += g_007b0660)
	{
		fn_0053735b_Object *particle = fn_inline_005375f6(field_2e0);
		if (!particle)
			return;
		tPoint3 position(
			frand() * field_1c58 * 0.65f + field_1c4c.x,
			frand() * field_1c58 * 0.65f + field_1c4c.y,
			frand() * field_1c58 * 0.65f + field_1c4c.z);
		matrix->mTransform(position);
		particle->fn_00537379(&position.x);
		particle->fn_00537399(now - time, velocity);
		if (!particle->m18)
			field_10[field_1c30++] = particle;
		field_1c78 = time;
	}
}

// FUNCTION: STARFLEETOP 0x005376cc
void tETrait_PlasmaVent::vfunction3(void *a)
{
	tView3D *view = (tView3D *)a;	// HYPOTHESIS: the argument is the 3D view (the slots called are tView3D's)
	tMatrix *matrix;

	if (!view || !field_1c30)
		return;

	if (field_1c88)
	{
		matrix = ((fn_005376cc_Callback)field_1c88)(field_1c8c);
	}
	else
	{
		tPhysicalEntity *entity = (tPhysicalEntity *)g_008e1060.fn_00424a24((tEntity *)vfunction8());
		if (!entity)
			return;
		matrix = entity->vfunction28(false);
	}
	if (!matrix)
		return;

	bool separate = (view->mGetCaps() & 0x10) != 0;
	if (separate)
	{
		view->mEnableZTest(1);
		view->mEnableZWrite(0);
	}
	else
	{
		view->mEnableZWriteAndTest(0);
	}

	tMatrix camera = view->mGetCameraMtx();
	view->mSetCameraMtx(g_00c32208);
	view->mSetModelMtx(g_00c32208);
	unsigned char blend = view->mEnableGlobalBlend(1);
	unsigned int shade = view->mSetShadeMode(3);
	unsigned int cull = view->mSetCullMode(0);
	view->mVtxColor(1.0f, 1.0f, 1.0f);
	view->mPrimitiveTexID(g_0092f5fc);
	if (view->mBeginPrimitive((ePrimitiveType)7))
	{
		int i;
		for (i = 0; i < field_1c30; i++)
		{
			fn_0053735b_Object *particle = (fn_0053735b_Object *)field_10[i];
			camera.mTransform(particle->m0c, particle->m00);
		}

		// An insertion sort on the transformed depth.
		for (i = 1; i < field_1c30; i++)
		{
			for (int j = i; j != 0; j--)
			{
				fn_0053735b_Object *one = (fn_0053735b_Object *)field_10[j];
				fn_0053735b_Object *two = (fn_0053735b_Object *)field_10[j - 1];
				if (one->m0c.z >= two->m0c.z)
					break;
				field_10[j] = two;
				field_10[j - 1] = one;
			}
		}

		for (i = 0; i < field_1c30; i++)
		{
			fn_0053735b_Object *particle = (fn_0053735b_Object *)field_10[i];
			float size = field_1c58;
			tPoint3 corner(particle->m0c.x - size, particle->m0c.y + size, particle->m0c.z);
			tPoint3 a(corner);
			corner.y = particle->m0c.y - size;
			tPoint3 b(corner);
			corner.x = particle->m0c.x + size;
			tPoint3 c(corner);
			corner.y = particle->m0c.y + size;
			tPoint3 d(corner);

			unsigned long frame = particle->m20;
			float u = fn_004baeb1(1.0f) * ((frame * 16) & 0xff) + 0.251f;
			float v;
			if (frame < 16)
				v = fn_004baeb1(48.0f);
			else
				v = fn_004baeb1(33.0f);
			float bright = (2.4f - particle->m1c) * 0.41666666f;
			view->mVtxColor(bright, bright, bright);
			float v2 = v + 0.0605390625f;	// 15.498 / 256
			view->mVtxTexCoord(u, v2);
			view->mVtxCoord(a);
			view->mVtxTexCoord(u, v);
			view->mVtxCoord(b);
			float u2 = u + 0.0605390625f;
			view->mVtxTexCoord(u2, v);
			view->mVtxCoord(c);
			view->mVtxTexCoord(u2, v2);
			view->mVtxCoord(d);
		}
		view->mEndPrimitive();
	}
	view->mEnableGlobalBlend(blend);
	view->mSetCullMode(cull);
	view->mSetShadeMode(shade);
	view->mSetCameraMtx(camera);
	if (separate)
		view->mEnableZWrite(1);
	else
		view->mEnableZWriteAndTest(1);
}

// FUNCTION: STARFLEETOP 0x00537a9c
int tETrait_PlasmaVent::vfunction5(int aMode, tPoint3 *aPoint, float *aValue)
{
	switch (aMode)
	{
	case 1:
	{
		field_1c58 = *aValue * 0.5f;
		field_1c4c = aPoint[0];
		field_1c34 = aPoint[1];
		field_1c68 = 1.0 / ((frand() + 1.0f) * g_007969c0);
		double now = g_00c7c150;
		field_1c70 = now;
		field_1c80 = now;
		field_1c78 = now;
		break;
	}
	case 0x1000:
		field_1c88 = aPoint;
		field_1c8c = aValue;
		break;
	}
	return 1;
}

// The class is in unsorted/tETrait_Creator_PlasmaVent.h; empty lines keep the line numbers.
#include "unsorted/tETrait_Creator_PlasmaVent.h"






// HYPOTHESIS: the name; the one instance (0x00c32200) registers the creator at startup.
// FUNCTION: STARFLEETOP 0x00537b65
// FUNCTION: STARFLEETOP 0x00537b59
// FUNCTION: STARFLEETOP 0x00537b4f
tETrait_Creator_PlasmaVent g_00c32200;
