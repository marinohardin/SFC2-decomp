// Unit:      unsorted/fn_0049D4A1.cpp
// Functions: 0x0049d4a1 to 0x0049d73c, 3 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#define tvectormath_destructor
#include "Tiger/tvectormath.h"

float fn_005050e2( float value );

// HYPOTHESIS: the Mirak reticles' texture coordinates, from pixel positions held in constants.
extern float g_00795bf4;
extern const float g_007961b8;
extern const float g_00796870;
extern const float g_00798368;
extern const float g_0079c7bc;
extern const float g_007a0920;
extern const float g_007a0a98;
extern const float g_007a0ab8;
extern const float g_007a0b4c;
extern const float g_007a0b50;
extern const float g_007a0b68;
extern const float g_007a0b74;
extern const float g_007a0bbc;
extern const float g_007a0bf0;
extern const float g_007a0bf4;
extern const float g_007a0bf8;
extern const float g_007a0bfc;
extern const float g_007a0c00;
extern const float g_007a0c04;
extern const float g_007a0c08;
extern const float g_007a0c0c;
extern const float g_007a0c10;
extern const float g_007a0c14;
extern const float g_007a0c18;
extern const float g_007a0c1c;
extern const float g_007a0c20;
extern const float g_007a0be0;

// HYPOTHESIS: a global matrix at 0x00917af0.
// FUNCTION: STARFLEETOP 0x0049d479
// FUNCTION: STARFLEETOP 0x0049d48a
tMatrix gMatrix_00917af0;

// HYPOTHESIS: four pairs of opposite corners in each table, since one initializer fills all sixteen
// values. tMirakOutlinedRedicle.cpp reads the second pair of each, as g_00917b48 and g_00917b88.
// MATCH-ONLY: the initial values are macros because the manifest tool reads a global's definition
// only when its line holds no parenthesis.
#define g_00917b38_VALUE { \
	{ { fn_005050e2( g_0079c7bc ), fn_005050e2( g_00798368 ) }, { fn_005050e2( g_007a0c04 ), fn_005050e2( g_007a0b68 ) } }, \
	{ { fn_005050e2( g_007a0c00 ), fn_005050e2( g_007a0b4c ) }, { fn_005050e2( g_007a0b74 ), fn_005050e2( g_007a0920 ) } }, \
	{ { fn_005050e2( g_00795bf4 ), fn_005050e2( g_007a0b50 ) }, { fn_005050e2( g_007a0ab8 ), fn_005050e2( g_007a0bfc ) } }, \
	{ { fn_005050e2( g_007a0bf8 ), fn_005050e2( g_007a0bf4 ) }, { fn_005050e2( g_007a0a98 ), fn_005050e2( g_007a0bf0 ) } } }
// FUNCTION: STARFLEETOP 0x0049d4a1
tPoint2 g_00917b38[4][2] = g_00917b38_VALUE;

#define g_00917b78_VALUE { \
	{ { fn_005050e2( g_00796870 ), fn_005050e2( g_00798368 ) }, { fn_005050e2( g_007a0c20 ), fn_005050e2( g_007a0c1c ) } }, \
	{ { fn_005050e2( g_007a0c18 ), fn_005050e2( g_007a0b4c ) }, { fn_005050e2( g_007a0c14 ), fn_005050e2( g_007a0c1c ) } }, \
	{ { fn_005050e2( g_007a0ab8 ), fn_005050e2( g_007a0b50 ) }, { fn_005050e2( g_007a0c10 ), fn_005050e2( g_007961b8 ) } }, \
	{ { fn_005050e2( g_007a0bbc ), fn_005050e2( g_007a0b50 ) }, { fn_005050e2( g_007a0c0c ), fn_005050e2( g_007a0c08 ) } } }
// FUNCTION: STARFLEETOP 0x0049d5e9
tPoint2 g_00917b78[4][2] = g_00917b78_VALUE;

// HYPOTHESIS: the size of the reticle starts at its largest.
// FUNCTION: STARFLEETOP 0x0049d731
float g_00917ae8 = g_007a0be0;
