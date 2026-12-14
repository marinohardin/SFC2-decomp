// Unit:      unsorted/fn_004C5000.cpp
// Functions: 0x004c525d to 0x004c52d1, 5 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: a string copy that cannot throw; the original constructor sets up no unwinding.
void __cdecl fn_007364c0(char* aDest, const char* aSource) throw();

#include "unsorted/tHelpWinMgr_SFC.h"
// tHelpWinMgr_Base and tHelpWinMgr_SFC are in unsorted/tHelpWinMgr_SFC.h; empty lines keep the
// line numbers.


















// FUNCTION: STARFLEETOP 0x004c528d
tHelpWinMgr_SFC::tHelpWinMgr_SFC()
    : m04(0), m08(0), m0c(0)
{
    fn_007364c0(m0d, "assets/help/");
}

// FUNCTION: STARFLEETOP 0x004c52b5
// FUNCTION: STARFLEETOP 0x004c52d1
tHelpWinMgr_SFC::~tHelpWinMgr_SFC()
{
    fn_004c533a();
}
