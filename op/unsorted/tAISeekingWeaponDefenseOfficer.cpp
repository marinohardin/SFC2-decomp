// Unit:      unsorted/tAISeekingWeaponDefenseOfficer.cpp
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tAICaptain.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tAIWeaponOfficer.h"
#include "unsorted/tObject_0042496f_member96.h"

extern tEntityMgr g_008e1060;

// FUNCTION: STARFLEETOP 0x0051a5d0
tAISeekingWeaponDefenseOfficer::tAISeekingWeaponDefenseOfficer(int aShipID)
	: tAIOfficer(aShipID)
{
	// MATCH-ONLY: the members at +0x70 and +0x1b4, written by offset. The object is 0x1b8 bytes,
	// but declaring the members in tAICaptain.h lowers tAICaptain's constructor's partial score
	// (10.02% to 9.98%). HYPOTHESIS: the types; only the stores of zero are seen.
	*(int *)((char *)this + 0x70) = 0;
	*(int *)((char *)this + 0x1b4) = 0;
	tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.fn_0042496f(fShipID);
	if (ship)
	{
		tObject_0042496f_member96 *cloak = ship->field_0xad4->vfunction96();
		bool flag;
		if (!cloak || !cloak->vfunction102(&flag))
		{
			tObject_0042496f_weapon **weapons = ship->field_0xad4->vfunction58();
			for (int i = 0; i < 25; i++)
			{
				tObject_0042496f_weapon *weapon = weapons[i];
				if (weapon && ((weapon->field_0xf8 >= 8 && weapon->field_0xf8 <= 10) || weapon->field_0xf8 == 12))
					weapon->vfunction65(12);
			}
		}
	}
}

// FUNCTION: STARFLEETOP 0x0051a6a3
bool tAISeekingWeaponDefenseOfficer::vfunction3()
{
	tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.fn_0042496f(fShipID);
	if (ship && ship->field_0xad4->vfunction76())
		return true;
	return false;
}

// FUNCTION: STARFLEETOP 0x0051a91b
bool tAISeekingWeaponDefenseOfficer::fn_005240fa(float amount)
{
	return tEnergyRequest::fn_005240fa(amount);
}
