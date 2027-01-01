// Unit:      unsorted/tAIHeavyPhaserOfficer.cpp
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tAIWeaponOfficer.h"
#include "unsorted/tEntity.h"
#include "unsorted/tEntityMgr.h"

extern tEntityMgr g_008e1060;

// The class is in unsorted/tAIHeavyPhaserOfficer.h; empty lines keep the line numbers.
#include "unsorted/tAIHeavyPhaserOfficer.h"
#include <stdlib.h>
#include "Tiger/tvectormath.h"

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose empty destructor is folded to 0x004bd431;
// no code names the object or its class.
// FUNCTION: STARFLEETOP 0x0051263c
void fn_0051263c()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: a matrix at 0x0096d7c8 that starts as identity; no unit reads it by name yet.
// FUNCTION: STARFLEETOP 0x0051264d
tMatrix g_0096d7c8;

// FUNCTION: STARFLEETOP 0x0051265f
tAIHeavyPhaserOfficer::tAIHeavyPhaserOfficer(int aPowerParam, int aOfficerParam)
	: tAIWeaponOfficer(aPowerParam, aOfficerParam, 0x23, 0x24)
{
	fNumEntries = 0;
	for (int i = 0; i < 15; i++)
		fEntries[i].fWeapon = 0;
	tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.fn_0042496f(fShipID);
	if (ship)
	{
		tObject_0042496f_weapon **weapons = ship->field_0xad4->vfunction58();
		for (int i = 0; i < 25; i++)
		{
			tObject_0042496f_weapon *weapon = weapons[i];
			if (weapon && weapon->field_0xf8 >= fMinType && weapon->field_0xf8 <= fMaxType)
			{
				fEntries[fNumEntries].fWeapon = weapon;
				fEntries[fNumEntries].fIndex = i;
				fNumEntries++;
			}
		}
	}
}

// FUNCTION: STARFLEETOP 0x00512711
// HYPOTHESIS: passes the weapon entry's index and the fields of param_3 to param_2 before
// the base computes the value; what fn_00428ce4 records is not known.
float tAIHeavyPhaserOfficer::vfunction18(int8u param_1, tObject_00429103 *param_2,
	tObject_005142b3_entry *param_3)
{
	param_2->fn_00428ce4(fEntries[param_1].fIndex, param_3->field_0x0, param_3->field_0x4);
	return tAIWeaponOfficer::vfunction18(param_1, param_2, param_3);
}
