// Unit:      unsorted/fn_004895F4.cpp
// Functions: 0x004895f4 to 0x00489610, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

namespace tState_Namespace_Upsell { class tState_Upsell; }

extern tState_Namespace_Upsell::tState_Upsell g_00915c48;

// HYPOTHESIS: the owner is unknown; the function answers the address of the tState_Upsell global.
// FUNCTION: STARFLEETOP 0x00489610
tState_Namespace_Upsell::tState_Upsell *fn_00489610()
{
	return &g_00915c48;
}
