// Unit:      unsorted/fn_0047B81C.cpp
// Functions: 0x0047b81c to 0x0047b834, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#define tvectormath_destructor
#include "Tiger/tvectormath.h"

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x0047b81c
void fn_0047b81c()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x0047b828
void fn_0047b828()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x0047b834
void fn_0047b834()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: a global matrix at 0x00913260; its name is not known.
// FUNCTION: STARFLEETOP 0x0047b845
tMatrix g_00913260;
