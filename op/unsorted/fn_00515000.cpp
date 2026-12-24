// Unit:      unsorted/fn_00515000.cpp
// Functions: 0x0051503d to 0x005152ae, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_005249c5_List.h"
#include "unsorted/tAIDefensiveOfficer.h"
#include "unsorted/tEntityMgr.h"

extern tEntityMgr g_008e1060;

// FUNCTION: STARFLEETOP 0x00515288
int tAIDefensiveOfficer::fn_00515288()
{
	if (!g_008e1060.fn_0042496f(field_0x28))
		return 0;
	return field_0x20->fn_005249c5(fShipID, field_0x28);
}

// FUNCTION: STARFLEETOP 0x005152ae
int tAIDefensiveOfficer::fn_005152ae()
{
	if (!g_008e1060.fn_0042496f(field_0x28))
		return 0;
	return field_0x20->fn_005249c5(field_0x28, fShipID);
}
