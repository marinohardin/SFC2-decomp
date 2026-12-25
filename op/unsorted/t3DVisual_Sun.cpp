#include "unsorted/t3DVisual_Sun.h"
#include "unsorted/fn_008cc620_object.h"
#include "unsorted/tSphere.h"
#include "unsorted/tViewer_0042fd3f.h"

// FUNCTION: STARFLEETOP 0x0042f230
t3DVisual_Sun::t3DVisual_Sun()
{
	if (!g_008f5888)
	{
		g_008f5888 = true;
		g_008f5890.vfunction2(60.0f, 8, 16, tPoint3(1.0f, 1.0f, 1.0f), 1.0f);
		g_008f5890.vfunction5(g_008cc620->vfunction2("assets/textures/yellowsun.bmp", 1, 0, 0));
		g_008f5890.vfunction9(1.0f);
	}
}

// MATCH-ONLY: the class has no destructor of its own in the original (the compiler's implicit
// one; 0x0042f34a is the body it calls, which stores t3DVisual's vtable); this empty body only
// makes the compiler emit the deleting destructor and that body.
// FUNCTION: STARFLEETOP 0x0042f32e
// FUNCTION: STARFLEETOP 0x0042f34a
t3DVisual_Sun::~t3DVisual_Sun()
{
}

// FUNCTION: STARFLEETOP 0x0042f351
float t3DVisual_Sun::vfunction10()
{
	return 60.0f;
}

// MATCH-ONLY: the original sets no return value, though the base's slot returns int.
#pragma warning(disable:4716)
// FUNCTION: STARFLEETOP 0x0042f358
int t3DVisual_Sun::vfunction7(tViewer_0042fd3f *param_1, float param_2, int param_3)
{
	param_1->vfunction18(1);
	param_1->vfunction20(5);
	// HYPOTHESIS: the viewer is the object tSphere::vfunction4 takes.
	g_008f5890.vfunction4((fn_0040f87f_Target *)param_1);
}
