// Unit:      unsorted/fn_0047C000.cpp
// Functions: 0x0047c17b to 0x0047c197, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

namespace tState_Namespace_Setup { class tState_Setup; }

extern tState_Namespace_Setup::tState_Setup g_009132a8;

// HYPOTHESIS: the owner is unknown; the function answers the address of the tState_Setup global.
// FUNCTION: STARFLEETOP 0x0047c197
tState_Namespace_Setup::tState_Setup *fn_0047c197()
{
	return &g_009132a8;
}
