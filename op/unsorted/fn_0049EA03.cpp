// Unit:      unsorted/fn_0049EA03.cpp
// Functions: 0x0049e88c to 0x0049ea03, 5 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Tiger/tvectormath.h"

extern const float g_007a0c80;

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

// HYPOTHESIS: the size of the Orion reticles' brackets, at most g_007a0c80.
// FUNCTION: STARFLEETOP 0x0049e9f8
float g_00917c00 = g_007a0c80;
