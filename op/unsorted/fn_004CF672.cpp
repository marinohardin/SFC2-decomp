// Unit:      unsorted/fn_004CF672.cpp
// Functions: 0x004cf672 to 0x004cf67c, 2 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tSFCPlayer.h"

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004cf688 is not defined in a unit yet.
void fn_004cf688();

// HYPOTHESIS: a global tSFCPlayer at 0x00925898; its name is not known.
// FUNCTION: STARFLEETOP 0x004cf672
tSFCPlayer g_00925898;

// FUNCTION: STARFLEETOP 0x004cf67c
void fn_004cf67c()
{
	atexit(fn_004cf688);
}
