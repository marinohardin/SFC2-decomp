// Unit:      unsorted/fn_0049EA03.cpp
// Functions: 0x0049e88c to 0x0049ea03, 5 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Tiger/tvectormath.h"

extern float g_00795bf4;	// 4.0f
extern const float g_007961b0;
extern const float g_007961cc;
extern const float g_007a0a8c;
extern const float g_007a0c04;
extern const float g_007a0c80;
extern const float g_007a0c94;
extern const float g_007a0c98;
extern const float g_007a0c9c;

float fn_004edd2f( float value );
// MATCH-ONLY: a literal passed through an inline function is loaded with `fldz`, as the original
// does at 0x0049e8b4.
inline float fn_emit_0049e8b4( float value ) { return fn_004edd2f( value ); }

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the exit registration VC6 writes for a global object with an empty destructor
// (the lone `ret` at 0x004bd431). Written as a function: the object's empty initializer has no
// address of its own, so the definition cannot carry the claim.
// FUNCTION: STARFLEETOP 0x0049e88c
void fn_0049e88c()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: the matrix the Orion reticles set as the camera and model matrix.
// FUNCTION: STARFLEETOP 0x0049e89d
tMatrix gMatrix_00917c08;

// HYPOTHESIS: the texture coordinates of two opposite corners of the Orion reticles' four images.
// MATCH-ONLY: the initial value is a macro because the manifest tool reads a global's definition
// only when its line holds no parenthesis.
#define g_00917c50_VALUE { \
	{ { fn_emit_0049e8b4( 0.0f ), fn_004edd2f( g_007961cc ) }, { fn_004edd2f( g_007961b0 ), fn_004edd2f( g_00795bf4 ) } }, \
	{ { fn_004edd2f( g_007a0c9c ), fn_004edd2f( g_007961cc ) }, { fn_004edd2f( g_007a0a8c ), fn_004edd2f( g_00795bf4 ) } }, \
	{ { fn_004edd2f( g_007a0c98 ), fn_004edd2f( g_007961cc ) }, { fn_004edd2f( g_007a0c94 ), fn_004edd2f( g_00795bf4 ) } }, \
	{ { fn_004edd2f( g_007a0c04 ), fn_004edd2f( g_007961cc ) }, { fn_004edd2f( g_007961cc ), fn_004edd2f( g_00795bf4 ) } } }
// FUNCTION: STARFLEETOP 0x0049e8b4
tPoint2 g_00917c50[4][2] = g_00917c50_VALUE;

// HYPOTHESIS: the size of the Orion reticles' brackets, at most g_007a0c80.
// FUNCTION: STARFLEETOP 0x0049e9f8
float g_00917c00 = g_007a0c80;
