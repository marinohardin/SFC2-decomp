// Unit:      unsorted/fn_006FE2A0.cpp
// Functions: 0x006fe2a0 to 0x006fe330, 6 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "Common/Log/LogStream.h"

#include "unsorted/fn_0074d8ad_Object.h"

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x006fe2c0 is not defined in a unit yet.
void fn_006fe2c0();

// FUNCTION: STARFLEETOP 0x006fe2b0
void fn_006fe2b0()
{
	atexit(fn_006fe2c0);
}

// HYPOTHESIS: a global of an unnamed class at 0x00c7fc40; its name is not known.
// FUNCTION: STARFLEETOP 0x006fe2f0
// FUNCTION: STARFLEETOP 0x006fe2e0
fn_0074d8ad_Object g_00c7fc40;

// FUNCTION: STARFLEETOP 0x006fe330
// FUNCTION: STARFLEETOP 0x006fe320
nLog::tLogStream nLog::out;
