// Unit:      unsorted/fn_004C9951.cpp
// Functions: 0x004c9951 to 0x004c9a43, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_004c9951_owner.h"
#include "unsorted/tA3WeaponButton.h"







// FUNCTION: STARFLEETOP 0x004c9951
int fn_004c9951_owner::fn_004c9951(int a1)
{
	return fn_004c9962(a1, "A3_WEAPONARC");
}

// FUNCTION: STARFLEETOP 0x004c9a43
tA3WpPnlBtn* fn_004c9a43()
{
	return new tA3WpPnlBtn;
}
