// Unit:      unsorted/fn_006F8000.cpp
// Functions: 0x006f80b0 to 0x006f87b0, 8 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/fn_0074d8ad_Object.h"
#include "unsorted/fn_0074d41f_Object.h"
#include <ios>

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: a global of an unnamed class at 0x00c7f859; its name is not known.
// FUNCTION: STARFLEETOP 0x006f8760
fn_0074d41f_Object g_00c7f859;

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x006f8780 is not defined in a unit yet.
void fn_006f8780();

// FUNCTION: STARFLEETOP 0x006f8770
void fn_006f8770()
{
	atexit(fn_006f8780);
}

// HYPOTHESIS: compiler-made in the original, the atexit destructor of the ios_base::Init object
// at 0x00c7f859; written as a function because its registration above is one.
// FUNCTION: STARFLEETOP 0x006f8780
void fn_006f8780()
{
	((std::ios_base::Init*)&g_00c7f859)->~Init();
}

// HYPOTHESIS: a global of an unnamed class at 0x00c7f858; its name is not known.
// FUNCTION: STARFLEETOP 0x006f87c0
// FUNCTION: STARFLEETOP 0x006f87b0
// FUNCTION: STARFLEETOP 0x006f87a0
fn_0074d8ad_Object g_00c7f858;
