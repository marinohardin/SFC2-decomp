// Unit:      unsorted/fn_00719000.cpp
// Functions: 0x007196f0 to 0x00719740, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/fn_0074d41f_Object.h"
#include "unsorted/fn_0074d8ad_Object.h"

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: a global of an unnamed class at 0x00c7fda1; its name is not known.
// FUNCTION: STARFLEETOP 0x00719710
// FUNCTION: STARFLEETOP 0x00719700
// FUNCTION: STARFLEETOP 0x007196f0
fn_0074d41f_Object g_00c7fda1;






// HYPOTHESIS: a global of an unnamed class at 0x00c7fda0; its name is not known.
// FUNCTION: STARFLEETOP 0x00719750
// FUNCTION: STARFLEETOP 0x00719740
// FUNCTION: STARFLEETOP 0x00719730
fn_0074d8ad_Object g_00c7fda0;

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x00719780
void fn_00719780()
{
	atexit( fn_004bd431 );
}
