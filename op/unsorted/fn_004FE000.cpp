// Unit:      unsorted/fn_004FE000.cpp
// Functions: 0x004fe128 to 0x004fe1f1, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tFx_MineBlast.h"
#include "unsorted/tPrimitiveSphere.h"
#include "unsorted/fn_008cc620_object.h"

float frand();
extern float g_0092f61c;	// HYPOTHESIS: the effects' clock
extern const float g_00795d30;
extern const float g_007aa748;	// HYPOTHESIS: the largest speed on each axis
extern const float g_007aa74c;	// HYPOTHESIS: the largest turning speed
extern float g_007961a8;
extern tPrimitiveSphere g_009463a8;	// the sphere every mine blast draws
extern long g_00946528;	// HYPOTHESIS: the blast's texture handle
extern char g_0094652c;

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the sphere every mine blast draws; its name is not known.
// FUNCTION: STARFLEETOP 0x004fe128
tPrimitiveSphere g_009463a8;

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004fe13e is not defined in a unit yet.
void fn_004fe13e();

// FUNCTION: STARFLEETOP 0x004fe132
void fn_004fe132()
{
	atexit(fn_004fe13e);
}

// HYPOTHESIS: the start time, two random angles at +0x10 and random velocities at +0x2c and +0x38,
// as in the debris piece's constructor (0x004f316a).
// FUNCTION: STARFLEETOP 0x004fe159
fn_004fe159::fn_004fe159()
{
	float *f = (float *)pad_00;
	f[0] = g_0092f61c;
	f[4] = frand() * g_00795d30;
	f[5] = frand() * g_00795d30;
	f[14] = frand() * g_007aa74c * 2.0f - g_007aa74c;
	f[15] = frand() * g_007aa74c * 2.0f - g_007aa74c;
	f[11] = frand() * g_007aa748 * 2.0f - g_007aa748;
	f[12] = frand() * g_007aa748 * 2.0f - g_007aa748;
	f[13] = frand() * g_007aa748 * 2.0f - g_007aa748;
}

// FUNCTION: STARFLEETOP 0x004fe1f1
void fn_004fe1f1()
{
	if (!g_0094652c)
	{
		g_009463a8.vfunction2(1.0f, 4, 8, tPoint3(1.0f, 1.0f, 1.0f), g_007961a8);
		g_009463a8.vfunction5(g_008cc620->vfunction2("assets/textures/fireplasma.bmp", 1, 0, 0));
		g_009463a8.vfunction9(0.35f);
		g_00946528 = g_008cc620->vfunction2("assets/textures/mine-boom2.bmp", 1, 0, 0);
	}
	g_0094652c = 1;
}
