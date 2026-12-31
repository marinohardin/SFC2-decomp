// Unit:      unsorted/fn_00726BB0.cpp
// Functions: 0x00726bb0 to 0x00726ce0, 10 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <ios>
#include "unsorted/fn_0074d41f_Object.h"
#include "unsorted/tBrowser.h"
#include "unsorted/fn_0074d8ad_Object.h"

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: a global at 0x00c7fdcd, a std::ios_base::Init by what it calls; its name is not known.
// FUNCTION: STARFLEETOP 0x00726bd0
// FUNCTION: STARFLEETOP 0x00726bc0
// FUNCTION: STARFLEETOP 0x00726bb0
std::ios_base::Init g_00c7fdcd;

// HYPOTHESIS: a global of an unnamed class at 0x00c7fdcc; its name is not known.
// FUNCTION: STARFLEETOP 0x00726c10
// FUNCTION: STARFLEETOP 0x00726c00
// FUNCTION: STARFLEETOP 0x00726bf0
fn_0074d8ad_Object g_00c7fdcc;

// HYPOTHESIS: a global of an unnamed class at 0x00c7fdd1; its name is not known.
// FUNCTION: STARFLEETOP 0x00726c50
// FUNCTION: STARFLEETOP 0x00726c40
// FUNCTION: STARFLEETOP 0x00726c30
fn_0074d41f_Object g_00c7fdd1;

// HYPOTHESIS: a global of an unnamed class at 0x00c7fdd0; its name is not known.
// FUNCTION: STARFLEETOP 0x00726c90
// FUNCTION: STARFLEETOP 0x00726c80
// FUNCTION: STARFLEETOP 0x00726c70
fn_0074d8ad_Object g_00c7fdd0;

// HYPOTHESIS: the original's body is empty and shared with other classes.
// FUNCTION: STARFLEETOP 0x00726ca0
void tBrowser::vfunction43( tString &s )
{
}

void fn_004bd431();

// HYPOTHESIS: registers the empty destructor at 0x004bd431 for a global not identified.
// FUNCTION: STARFLEETOP 0x00726cd0
void fn_00726cd0()
{
	atexit( fn_004bd431 );
}
