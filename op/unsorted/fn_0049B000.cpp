// Unit:      unsorted/fn_0049B000.cpp
// Functions: 0x0049b34f to 0x0049b56a, 25 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Tiger/tvectormath.h"
#include "unsorted/fn_008cc620_object.h"

float fn_005050e2( float value );

// HYPOTHESIS: the Klingon reticles' texture coordinates, from pixel positions held in constants.
extern const float g_007a08fc;
extern const float g_007a0928;
extern const float g_007a0b48;
extern const float g_007a0b4c;
extern const float g_007a0b50;
extern const float g_007a0b54;
extern const float g_007a0b58;
extern const float g_007a0b5c;
extern const float g_007a0b60;
extern const float g_007a0b64;
extern const float g_007a0b68;
extern const float g_007a0b6c;
extern const float g_007a0b70;
extern const float g_007a0b74;
extern const float g_007a0b78;
extern const float g_007a0b7c;
extern const float g_0079de40;
extern const float g_0079e28c;

// MATCH-ONLY: the initial values are macros because the manifest tool reads a global's definition
// only when its line holds no parenthesis.
#define g_00917898_VALUE { { fn_005050e2( g_007a0b50 ), fn_005050e2( g_007a08fc ) }, { fn_005050e2( g_007a0b4c ), fn_005050e2( g_007a0b48 ) } }
// FUNCTION: STARFLEETOP 0x0049b340
tPoint2 g_00917898[2] = g_00917898_VALUE;

#define g_009178a8_VALUE { { fn_005050e2( g_007a0b50 ), fn_005050e2( g_007a0b58 ) }, { fn_005050e2( g_007a0b4c ), fn_005050e2( g_007a0b54 ) } }
// FUNCTION: STARFLEETOP 0x0049b398
tPoint2 g_009178a8[2] = g_009178a8_VALUE;

#define g_009178b8_VALUE { { fn_005050e2( g_007a0928 ), fn_005050e2( g_007a0b5c ) }, { fn_005050e2( g_0079de40 ), fn_005050e2( g_0079e28c ) } }
// FUNCTION: STARFLEETOP 0x0049b3f0
tPoint2 g_009178b8[2] = g_009178b8_VALUE;

#define g_009178c8_VALUE { { fn_005050e2( g_007a0928 ), fn_005050e2( g_007a0b64 ) }, { fn_005050e2( g_0079de40 ), fn_005050e2( g_007a0b60 ) } }
// FUNCTION: STARFLEETOP 0x0049b448
tPoint2 g_009178c8[2] = g_009178c8_VALUE;

#define g_009178d8_VALUE { { fn_005050e2( g_007a0b74 ), fn_005050e2( g_007a0b70 ) }, { fn_005050e2( g_007a0b6c ), fn_005050e2( g_007a0b68 ) } }
// FUNCTION: STARFLEETOP 0x0049b4a0
tPoint2 g_009178d8[2] = g_009178d8_VALUE;

// HYPOTHESIS: a fourth pair of texture coordinates; no decompiled code reads it yet.
#define g_009178e8_VALUE { { fn_005050e2( g_007a0b74 ), fn_005050e2( g_007a0b7c ) }, { fn_005050e2( g_007a0b6c ), fn_005050e2( g_007a0b78 ) } }
// FUNCTION: STARFLEETOP 0x0049b4f8
tPoint2 g_009178e8[2] = g_009178e8_VALUE;

extern char g_009178fc;
// HYPOTHESIS: three targeting reticle texture handles.
extern long g_0084eff4[3];

// FUNCTION: STARFLEETOP 0x0049b56a
void fn_0049b56a()
{
	if( !g_009178fc )
	{
		g_0084eff4[0] = g_008cc620->vfunction2( "assets/textures/TargetingRedicles.bmp", 1, 0, 0 );
		g_0084eff4[1] = g_008cc620->vfunction2( "assets/textures/TargetingRedicles-noise1.bmp", 1, 0, 0 );
		g_0084eff4[2] = g_008cc620->vfunction2( "assets/textures/TargetingRedicles-noise2.bmp", 1, 0, 0 );
	}
	g_009178fc = 1;
}
