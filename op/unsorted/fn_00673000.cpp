// Unit:      unsorted/fn_00673000.cpp
// Functions: 0x00673020 to 0x00673850, 10 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/tListBox_Base.h"

// HYPOTHESIS: the type of this global is unknown.
extern char g_00c68ba8;

// HYPOTHESIS: the function answers the address of the global g_00c68ba8.
// FUNCTION: STARFLEETOP 0x00673840
int c_00c68c24_Object::fn_00673840()
{
	return (int)&g_00c68ba8;
}
