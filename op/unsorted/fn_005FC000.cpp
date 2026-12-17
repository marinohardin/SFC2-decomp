// Unit:      unsorted/fn_005FC000.cpp
// Functions: 0x005fc015 to 0x005fc069, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Thread/Optex.h"

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x005fc021 is not defined in a unit yet.
void fn_005fc021();

// FUNCTION: STARFLEETOP 0x005fc015
void fn_005fc015()
{
	atexit(fn_005fc021);
}

// HYPOTHESIS: returns the thread state whose default use the optex takes; the name is not known.
tThreadState *fn_005d4c97();

// MATCH-ONLY: the manifest reads a global's definition only without a parameter list.
#define DEFAULT_THREAD_USE fn_005d4c97()->DefaultThreadObjectUse()

// HYPOTHESIS: a global optex at 0x00c39a10; its name is not known.
// FUNCTION: STARFLEETOP 0x005fc069
// FUNCTION: STARFLEETOP 0x005fc048
tOptex g_00c39a10 = DEFAULT_THREAD_USE;
