// Unit:      unsorted/fn_0071E990.cpp
// Functions: 0x0071e990 to 0x0071eb90, 10 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/fn_0074d8ad_Object.h"

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x0071eac0 is not defined in a unit yet.
void fn_0071eac0();

// FUNCTION: STARFLEETOP 0x0071eab0
void fn_0071eab0()
{
	atexit(fn_0071eac0);
}

// HYPOTHESIS: a global of an unnamed class at 0x00c7fdb4; its name is not known.
// FUNCTION: STARFLEETOP 0x0071eaf0
// FUNCTION: STARFLEETOP 0x0071eae0
fn_0074d8ad_Object g_00c7fdb4;

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x0071eb60
void fn_0071eb60()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x0071eb70
void fn_0071eb70()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x0071eb80
void fn_0071eb80()
{
	atexit(fn_004bd431);
}
