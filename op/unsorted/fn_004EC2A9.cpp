// Unit:      unsorted/fn_004EC2A9.cpp
// Functions: 0x004ec2a9 to 0x004ec2a9, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tFx_ADDBlast.h"
#include "unsorted/tPrimitiveSphere.h"
#include "unsorted/fn_008cc620_object.h"

#include "unsorted/g_0092f2d0_Owner.h"
extern long g_0092f460;	// HYPOTHESIS: the blast's texture handle
extern char g_0092f464;
extern float g_007961a8;

// FUNCTION: STARFLEETOP 0x004ec2a9
void fn_004ec2a9()
{
	if (!g_0092f464)
	{
		g_0092f2d0_Owner::g_0092f2d0.vfunction2(1.0f, 4, 8, tPoint3(1.0f, 1.0f, 1.0f), g_007961a8);
		g_0092f2d0_Owner::g_0092f2d0.vfunction5(g_008cc620->vfunction2("assets/textures/fireplasma.bmp", 1, 0, 0));
		g_0092f2d0_Owner::g_0092f2d0.vfunction9(0.35f);
		g_0092f460 = g_008cc620->vfunction2("assets/textures/anti-drone.bmp", 1, 0, 0);
	}
	g_0092f464 = 1;
}
