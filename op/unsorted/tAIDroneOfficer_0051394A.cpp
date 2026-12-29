// Unit:      unsorted/tAIDroneOfficer_0051394A.cpp
// Functions: 0x0051394a to 0x0051394a, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tAIDroneOfficer.h"
#include "unsorted/tEntity.h"
#include "unsorted/tEntityMgr.h"

extern tEntityMgr g_008e1060;

// HYPOTHESIS: while the byte at +0x3fc is set, and unless the last argument is, the officer picks
// nothing: it clears its choice for the target. Otherwise it does what every weapon officer does.
// FUNCTION: STARFLEETOP 0x0051394a
float tAIDroneOfficer::vfunction11_for_tAIOfficer(int *param_1, int param_2, tObject_005142b3 *param_3, int param_4)
{
	if (!g_008e1060.fn_0042496f(fShipID))
		return 0.0f;
	field_0x30 = param_2;
	if (!field_0x3fc || (char)param_4)
		return tAIWeaponOfficer::vfunction11_for_tAIOfficer(param_1, param_2, param_3, param_4);
	tObject_00513d0f *obj = &field_0x188[param_1[1] * 4 + param_1[2]];
	obj->fn_00513d1b();
	for (int i = 0; i < fNumEntries; i++)
		obj->field_0x4[i] = 0;
	return 0.0f;
}
