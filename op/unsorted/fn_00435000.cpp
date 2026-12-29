// Unit:      unsorted/fn_00435000.cpp
// Functions: 0x0043506a to 0x0043509f, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#define PART_GLOBAL_OBJECT
#include "Tiger/tpart.h"
#include "Tiger/tFSSession.h"

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x00435076 is not defined in a unit yet.
void fn_00435076();

// FUNCTION: STARFLEETOP 0x0043506a
void fn_0043506a()
{
	atexit(fn_00435076);
}

// HYPOTHESIS: the global twFileSystemPart at 0x00905a20; its name is not known.
// FUNCTION: STARFLEETOP 0x0043509f
twFileSystemPart g_00905a20;
