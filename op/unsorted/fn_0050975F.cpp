// Unit:      unsorted/fn_0050975F.cpp
// Functions: 0x0050975f to 0x00509e09, 14 in op/UNITS.tsv
// Profile:   game-release (harness/units.json)

#include <stdlib.h>
#include <time.h>
#include "unsorted/fn_00402fe2_sstream.h"
#include <string>

#include "Tiger/tvectormath.h"
#include "unsorted/fn_005ee1f6_owner.h"
#include "unsorted/t3DModel.h"
#include "unsorted/tApp3dBase.h"	// tView3D
#include "unsorted/tObject_0090b730.h"

// HYPOTHESIS: the global holds an object whose second virtual returns its replacement. It keeps
// a model: the three slots 0x0050975f calls on field_160 take t3DModel's arguments.
class fn_00967bc0_Object {
public:
	virtual void vfunction0();
	virtual fn_00967bc0_Object* vfunction1();
	void fn_0050975f(tView3D *view);

	char pad_004[0x154];
	tEntry_0042f918 *field_158;
	int field_15c;
	t3DModel *field_160;
};

extern tMatrix gMatrix_00967bc8;	// HYPOTHESIS: an identity matrix

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a library static's exit destructor; which static
// is not known.
// FUNCTION: STARFLEETOP 0x0050973c
void fn_0050973c()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: a global matrix at 0x00967bc8; its name is not known.
// FUNCTION: STARFLEETOP 0x0050974d
tMatrix gMatrix_00967bc8;

// Draws the model around the camera: the camera matrix without its translation, and no depth test.
// FUNCTION: STARFLEETOP 0x0050975f
void fn_00967bc0_Object::fn_0050975f(tView3D *view)
{
	t3DModel *model = field_160;
	if (model != 0) {
		unsigned char depth = (unsigned char)(view->mGetCaps() & 1);
		if (depth)
			view->mEnableZWriteAndTest(0);
		const tMatrix &current = view->mGetCameraMtx();
		tMatrix saved = current;
		tMatrix camera = current;
		camera.mGetMtx4x4()[0][3] = 0.0f;
		camera.mGetMtx4x4()[1][3] = 0.0f;
		camera.mGetMtx4x4()[2][3] = 0.0f;
		view->mSetCameraMtx(camera);
		view->mSetModelMtx(gMatrix_00967bc8);
		unsigned int cull = view->mSetCullMode(1);
		unsigned int shade = view->mSetShadeMode(3);
		unsigned char blend = view->mEnableGlobalBlend(0);
		model->fn_0042e155(5);
		model->fn_0042e141(3);
		model->vfunction3(view, field_158, 0.0f, 0);
		view->mSetCameraMtx(saved);
		view->mEnableGlobalBlend(blend);
		view->mSetModelMtx(gMatrix_00967bc8);
		view->mSetShadeMode(shade);
		view->mSetCullMode(cull);
		if (depth)
			view->mEnableZWriteAndTest(1);
	}
}

extern fn_00967bc0_Object* g_00967bc0;
extern bool g_00967c0c;	// set once the random numbers are seeded

class tMatchedMission;
class tObject_00413a8d_arg;
std::ostream& __cdecl fn_00404e8a(std::ostream& os, const std::string& str);
tMatchedMission *fn_005edc3b();
tObject_00413a8d_arg *fn_0042f39a(const char *aName);

// Returns the file name of a random backdrop.
// FUNCTION: STARFLEETOP 0x00509899
std::string fn_00509899()
{
	if (!g_00967c0c) {
		g_00967c0c = true;
		srand(time(0));
	}
	float fraction = rand() / (RAND_MAX + 1.0f);
	int number = (int)(fraction * 32.0f);
	std::stringstream name;
	if (number > 9)
		name << "space" << number << ".mod";
	else
		name << "space0" << number << ".mod";
	return name.str();
}

// Loads the backdrop: the mission's own in two of the game's states, a random one otherwise.
// FUNCTION: STARFLEETOP 0x00509970
void fn_00509970()
{
	std::stringstream path;
	int state = gObject_0090b730.fn_0060ca4f();
	if (state == 4 || state == 5)
		fn_00404e8a(path << "assets/models/space/", reinterpret_cast<fn_005ee1f6_owner *>(fn_005edc3b())->fn_005ee218());
	else
		fn_00404e8a(path << "assets/models/space/", fn_00509899());
	std::string name = path.str();
	fn_00967bc0_Object *model = (fn_00967bc0_Object *)fn_0042f39a(name.c_str());
	if (g_00967bc0 != 0)
		g_00967bc0->vfunction1();
	g_00967bc0 = model;
}

// FUNCTION: STARFLEETOP 0x00509a9a
void fn_00509a9a()
{
	if (g_00967bc0 != 0) {
		g_00967bc0 = g_00967bc0->vfunction1();
	}
}

extern char g_008584a2;
// HYPOTHESIS: the parameter is an object whose virtual in slot 9 returns flags.
class fn_00509aaf_View {
public:
	virtual void vfunction0();
	virtual void vfunction1();
	virtual void vfunction2();
	virtual void vfunction3();
	virtual void vfunction4();
	virtual void vfunction5();
	virtual void vfunction6();
	virtual void vfunction7();
	virtual void vfunction8();
	virtual unsigned long vfunction9();
};

// FUNCTION: STARFLEETOP 0x00509aaf
void fn_00509aaf(fn_00509aaf_View *view)
{
	unsigned long flags = view->vfunction9();
	if ((flags & 0x20) != 0 && g_008584a2 != 0 && g_00967bc0 != 0) {
		g_00967bc0->fn_0050975f((tView3D *)view);
	}
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// HYPOTHESIS: one more such registration.
// FUNCTION: STARFLEETOP 0x00509b18
void fn_00509b18()
{
	atexit(fn_004bd431);
}

// FUNCTION: STARFLEETOP 0x00509b24
void fn_00509b24()
{
	atexit(fn_004bd431);
}

// FUNCTION: STARFLEETOP 0x00509b30
void fn_00509b30()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: a global matrix at 0x00967c20; its name is not known.
// FUNCTION: STARFLEETOP 0x00509b41
tMatrix gMatrix_00967c20;

// HYPOTHESIS: the global holds an allocator-like object whose second virtual releases a pointer.
class fn_008cc620_Object {
public:
	virtual void vfunction0();
	virtual void vfunction1(void *p);
	virtual void* vfunction2(const char *name, int a, int b, int c);
};

extern fn_008cc620_Object* g_008cc620;

// HYPOTHESIS: three owned pointers followed by an active flag byte.
class fn_00509ba2_Holder {
public:
	void* m_ptr[3];
	char m_active;
	fn_00509ba2_Holder() : m_active(0) {}
	void fn_00509b60();
	void fn_00509ba2();
	void fn_00509bd1(tView3D *view, const tPoint3 &center);
};

// HYPOTHESIS: the space dust textures at 0x00967c10; its name is not known.
// FUNCTION: STARFLEETOP 0x00509b58
fn_00509ba2_Holder g_00967c10;

// FUNCTION: STARFLEETOP 0x00509b60
void fn_00509ba2_Holder::fn_00509b60()
{
	if (m_active == 0) {
		m_active = 1;
		m_ptr[0] = 0;
		m_ptr[1] = g_008cc620->vfunction2("assets/textures/spacedustlight.BMP", 1, 0, 0);
		m_ptr[2] = g_008cc620->vfunction2("assets/textures/spacedustheavy.BMP", 1, 0, 0);
	}
}

// FUNCTION: STARFLEETOP 0x00509ba2
void fn_00509ba2_Holder::fn_00509ba2()
{
	if (m_active != 0) {
		m_active = 0;
		for (int i = 0; i < 3; i++) {
			if (m_ptr[i] != 0) {
				g_008cc620->vfunction1(m_ptr[i]);
				m_ptr[i] = 0;
			}
		}
	}
}

extern int g_008584d8;	// "3D" "spacedust": the texture to draw, 0 for none
extern tMatrix gMatrix_00967c20;	// HYPOTHESIS: an identity matrix

// Draws the space dust: one textured square around the center.
// FUNCTION: STARFLEETOP 0x00509bd1
void fn_00509ba2_Holder::fn_00509bd1(tView3D *view, const tPoint3 &center)
{
	if ((unsigned int)g_008584d8 < 3 && m_ptr[g_008584d8] != 0) {
		unsigned char depth = (unsigned char)(view->mGetCaps() & 1);
		if (depth)
			view->mEnableZWriteAndTest(0);
		unsigned char blend = view->mEnableGlobalBlend(1);
		unsigned int cull = view->mSetCullMode(0);
		unsigned int shade = view->mSetShadeMode(3);
		view->mSetModelMtx(gMatrix_00967c20);
		view->mPrimitiveTexID((int)m_ptr[g_008584d8]);
		view->mVtxColor(0.2f, 0.2f, 0.2f);
		if (view->mBeginPrimitive((ePrimitiveType)7)) {
			float left = center.x - 400.0f;
			float top = center.y - 400.0f;
			float right = center.x + 400.0f;
			float bottom = center.y + 400.0f;
			float u0 = left * 0.005f;
			float v0 = top * 0.005f;
			float u1 = right * 0.005f;
			float v1 = bottom * 0.005f;
			view->mVtxTexCoord(u0, v0);
			view->mVtxCoord(left, top, 0.0f);
			view->mVtxTexCoord(u0, v1);
			view->mVtxCoord(left, bottom, 0.0f);
			view->mVtxTexCoord(u1, v1);
			view->mVtxCoord(right, bottom, 0.0f);
			view->mVtxTexCoord(u1, v0);
			view->mVtxCoord(right, top, 0.0f);
			view->mEndPrimitive();
		}
		view->mSetShadeMode(shade);
		view->mSetCullMode(cull);
		view->mEnableGlobalBlend(blend);
		if (depth)
			view->mEnableZWriteAndTest(1);
	}
}

extern fn_00509ba2_Holder g_00967c10;

// FUNCTION: STARFLEETOP 0x00509df5
void fn_00509df5()
{
	g_00967c10.fn_00509b60();
}

// FUNCTION: STARFLEETOP 0x00509dff
void fn_00509dff()
{
	g_00967c10.fn_00509ba2();
}

// FUNCTION: STARFLEETOP 0x00509e09
void fn_00509e09(int *view, tPoint3 center)
{
	if ((((fn_00509aaf_View *)view)->vfunction9() & 0x20) != 0) {
		g_00967c10.fn_00509bd1((tView3D *)view, center);
	}
}
