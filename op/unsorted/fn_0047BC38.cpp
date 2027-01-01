// Unit:      unsorted/fn_0047BC38.cpp
// Functions: 0x0047bc38 to 0x0047bc58, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tState_SelectGame.h"

// HYPOTHESIS: the object of the SelectGame state; its name is not known.
// FUNCTION: STARFLEETOP 0x0047bc4e
// FUNCTION: STARFLEETOP 0x0047bc42
// FUNCTION: STARFLEETOP 0x0047bc38
tState_Namespace_Setup::tState_SelectGame g_00913238;

// HYPOTHESIS: the owner is unknown; the function answers the address of the global g_00913238.
// FUNCTION: STARFLEETOP 0x0047bc58
char *fn_0047bc58()
{
	return (char *)&g_00913238;
}
