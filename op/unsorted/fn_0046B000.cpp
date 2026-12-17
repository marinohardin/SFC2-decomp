// Unit:      unsorted/fn_0046B000.cpp
// Functions: 0x0046b43a to 0x0046b450, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

class tState_HotKeys;

extern tState_HotKeys g_0090e018;

// HYPOTHESIS: the owner is unknown; the function answers the address of the tState_HotKeys global.
// FUNCTION: STARFLEETOP 0x0046b450
tState_HotKeys *fn_0046b450()
{
	return &g_0090e018;
}
