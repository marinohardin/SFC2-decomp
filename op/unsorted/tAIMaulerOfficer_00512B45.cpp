// Unit:      unsorted/tAIMaulerOfficer_00512B45.cpp
// Functions: 0x00512b45 to 0x00512b45, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tAIMaulerOfficer.h"
#include "unsorted/tEntity.h"
#include "unsorted/tEntityMgr.h"

extern tEntityMgr g_008e1060;

// FUNCTION: STARFLEETOP 0x00512b45
float tAIMaulerOfficer::fn_00512b45()
{
	tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.fn_0042496f(fShipID);
	if (!ship)
		return 0.0f;
	tObject_0042496f_member91 *system = ship->field_0xad4->vfunction91();
	if (!system)
		return 0.0f;
	return system->vfunction79();
}
