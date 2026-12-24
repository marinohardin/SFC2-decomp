// Unit:      unsorted/fn_004CC6EA.cpp
// Functions: 0x004cc6ea to 0x004ccb97, 10 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#include "unsorted/tSFCStatic.h"

#include "unsorted/tSFCPushBtn.h"

// HYPOTHESIS: a factory for tSFCPushBtn; the symbol table gives it no name.
// FUNCTION: STARFLEETOP 0x004ccb2d
tSFCPushBtn *fn_004ccb2d()
{
	return new tSFCPushBtn;
}

// HYPOTHESIS: a free function that makes a tSFCStatic; the type it returns is a guess (no
// caller's use of the result has been read).
// FUNCTION: STARFLEETOP 0x004ccb62
tSFCStatic *fn_004ccb62()
{
	return new tSFCStatic;
}
