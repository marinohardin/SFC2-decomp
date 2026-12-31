// Unit:      unsorted/fn_00484000.cpp
// Functions: 0x00484090 to 0x004840e3, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <string>

extern "C" int atexit(void (*func)(void));

#include "unsorted/tSndMgr_None.h"

extern tSndMgr_None g_00915608;

void fn_0048409c();

// FUNCTION: STARFLEETOP 0x00484090
void fn_00484090()
{
	atexit(fn_0048409c);
}

// HYPOTHESIS: the exit destructor of the global at 0x00915608, written as a function, as its
// registration above is.
// FUNCTION: STARFLEETOP 0x0048409c
void fn_0048409c()
{
	g_00915608.~tSndMgr_None();
}

// HYPOTHESIS: a global std::string at 0x009155f8; its name is not known.
// FUNCTION: STARFLEETOP 0x004840ef
// FUNCTION: STARFLEETOP 0x004840e3
// FUNCTION: STARFLEETOP 0x004840b0
std::string g_009155f8 = "StarfleetCommand2";
