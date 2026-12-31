// Unit:      unsorted/fn_004F6000.cpp
// Functions: 0x004f60a0 to 0x004f610f, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_008cc620_object.h"
#include "unsorted/tFx_HeavyPhoton.h"

extern char g_009346a0;
extern long g_00857b64;
extern const float g_007aa440;

float fn_005050e2( float value );

// MATCH-ONLY: the initial value is a macro because the manifest tool reads a global's definition
// only when its line holds no brace or parenthesis.
#define g_00934690_VALUE { fn_005050e2( 64.0f ), fn_005050e2( 255.0f ), fn_005050e2( 127.0f ), fn_005050e2( 192.0f ) }
// HYPOTHESIS: one array of texture coordinates (u, v, u, v); one initializer stores all four.
// FUNCTION: STARFLEETOP 0x004f6091
float g_00934690[4] = g_00934690_VALUE;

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
