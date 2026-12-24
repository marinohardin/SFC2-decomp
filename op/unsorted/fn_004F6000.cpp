// Unit:      unsorted/fn_004F6000.cpp
// Functions: 0x004f60a0 to 0x004f610f, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_008cc620_object.h"
#include "unsorted/tFx_HeavyPhoton.h"

extern char g_009346a0;
extern long g_00857b64;
extern const float g_007aa440;

// FUNCTION: STARFLEETOP 0x004f60e4
void fn_004f60e4()
{
	if (!g_009346a0)
	{
		g_00857b64 = g_008cc620->vfunction2( "assets/textures/heavy-photon.bmp", 1, 0, 0 );
		g_009346a0 = 1;
	}
}

// FUNCTION: STARFLEETOP 0x004f610f
tFx_HeavyPhoton::tFx_HeavyPhoton()
{
	field_0e = 1;
	field_10 = g_007aa440;
	fn_004f60e4();
	field_3c = true;
}
