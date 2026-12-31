// Unit:      unsorted/fn_0040C000.cpp
// Functions: 0x0040c211 to 0x0040c236, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tSfcMouseMgr_Ex.h"

#include "unsorted/fn_00898c24_object.h"

// HYPOTHESIS: a global mouse manager at 0x00898b88; its name is not known.
// FUNCTION: STARFLEETOP 0x0040c227
// FUNCTION: STARFLEETOP 0x0040c21b
// FUNCTION: STARFLEETOP 0x0040c211
tSfcMouseMgr_Ex g_00898b88;

// HYPOTHESIS: the dynamic initializer of the mouse pointer at 0x00898c24, which names the
// manager above. Written as a function: VC6 puts a plain address constant in the data section,
// and the manifest tool reads no initial value with a call in it.
// FUNCTION: STARFLEETOP 0x0040c236
void fn_0040c236()
{
	g_00898c24 = (fn_00898c24_object *)&g_00898b88;
}
