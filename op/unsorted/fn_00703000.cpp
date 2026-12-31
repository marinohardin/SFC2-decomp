// Unit:      unsorted/fn_00703000.cpp
// Functions: 0x00703750 to 0x007038c0, 9 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/fn_0074d41f_Object.h"
#include "unsorted/fn_0074d8ad_Object.h"
#include <ios>

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

void fn_007037e0();

// HYPOTHESIS: registers the empty destructor at 0x004bd431 for a global not identified.
// FUNCTION: STARFLEETOP 0x007037a0
void fn_007037a0()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: a global of an unnamed class at 0x00c7fc55; its name is not known.
// FUNCTION: STARFLEETOP 0x007037c0
fn_0074d41f_Object g_00c7fc55;

// FUNCTION: STARFLEETOP 0x007037d0
void fn_007037d0()
{
	atexit(fn_007037e0);
}

// HYPOTHESIS: compiler-made in the original, the atexit destructor of the ios_base::Init object
// at 0x00c7fc55.
// FUNCTION: STARFLEETOP 0x007037e0
void fn_007037e0()
{
	((std::ios_base::Init*)&g_00c7fc55)->~Init();
}

// HYPOTHESIS: a global of an unnamed class at 0x00c7fc54; its name is not known.
// FUNCTION: STARFLEETOP 0x00703820
// FUNCTION: STARFLEETOP 0x00703810
// FUNCTION: STARFLEETOP 0x00703800
fn_0074d8ad_Object g_00c7fc54;

// HYPOTHESIS: registers the empty destructor at 0x004bd431 for a global not identified.
// FUNCTION: STARFLEETOP 0x00703850
void fn_00703850()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: a global of an unnamed class at 0x00c7fc59; its name is not known.
// FUNCTION: STARFLEETOP 0x00703890
// FUNCTION: STARFLEETOP 0x00703880
// FUNCTION: STARFLEETOP 0x00703870
fn_0074d41f_Object g_00c7fc59;

// HYPOTHESIS: a global of an unnamed class at 0x00c7fc58; its name is not known.
// FUNCTION: STARFLEETOP 0x007038d0
// FUNCTION: STARFLEETOP 0x007038c0
// FUNCTION: STARFLEETOP 0x007038b0
fn_0074d8ad_Object g_00c7fc58;
