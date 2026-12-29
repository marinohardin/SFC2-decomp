// Unit:      unsorted/fn_00434F19.cpp
// Functions: 0x00434f19 to 0x00434f97, 5 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#define PART_GLOBAL_OBJECT
#include "Tiger/tsay.h"
#include "Tiger/twdebug.h"
#define TWMEMORYPART_DESTRUCTOR
#include "Tiger/twMemoryPart.h"

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x00434f25 is not defined in a unit yet.
void fn_00434f25();

// FUNCTION: STARFLEETOP 0x00434f19
void fn_00434f19()
{
	atexit(fn_00434f25);
}

// HYPOTHESIS: the global twDebugPart at 0x00905a70; its name is not known.
// FUNCTION: STARFLEETOP 0x00434f4e
twDebugPart g_00905a70;

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x00434f64 is not defined in a unit yet.
void fn_00434f64();

// FUNCTION: STARFLEETOP 0x00434f58
void fn_00434f58()
{
	atexit(fn_00434f64);
}

// HYPOTHESIS: the global twMemoryPart at 0x00905a30; its name is not known.
// FUNCTION: STARFLEETOP 0x00434f8d
twMemoryPart g_00905a30;
