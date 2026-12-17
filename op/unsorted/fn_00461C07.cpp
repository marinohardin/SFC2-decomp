// Unit:      unsorted/fn_00461C07.cpp
// Functions: 0x00461c07 to 0x00461c23, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

namespace tState_Namespace_Credits { class tState_Credits; }

extern tState_Namespace_Credits::tState_Credits g_0090d2b0;

// HYPOTHESIS: the owner is unknown; the function answers the address of the tState_Credits global.
// FUNCTION: STARFLEETOP 0x00461c23
tState_Namespace_Credits::tState_Credits *fn_00461c23()
{
	return &g_0090d2b0;
}
