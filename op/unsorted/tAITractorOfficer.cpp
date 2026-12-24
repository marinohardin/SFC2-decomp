// Unit:      unsorted/tAITractorOfficer.cpp
// Functions: 0x0051b6a2 to 0x0051bc19, 6 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tAICaptain.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tPriorityPowerRequest.h"

extern tEntityMgr g_008e1060;

// FUNCTION: STARFLEETOP 0x0051b5ba
bool tAITractorOfficer::fn_005240fa(float amount)
{
	tEnergyRequest::fn_005240fa(amount);
	return false;
}

// FUNCTION: STARFLEETOP 0x0051b6a2
tAITractorOfficer::tAITractorOfficer(int aShipID)
	: tAIOfficer(aShipID)
{
	// MATCH-ONLY: members of this class not declared yet (see vfunction6). HYPOTHESIS: their types.
	char *self = reinterpret_cast<char *>(this);
	*reinterpret_cast<float *>(self + 0x1c) = 0.0f;
	*reinterpret_cast<float *>(self + 0x20) = 0.0f;
	*reinterpret_cast<float *>(self + 0x24) = 0.0f;
	self[0x28] = 0;
	*reinterpret_cast<float *>(self + 0x2c) = 0.0f;
	self[0x30] = 0;
	*reinterpret_cast<int *>(self + 0x34) = 0;
}

// FUNCTION: STARFLEETOP 0x0051b70e
void tAITractorOfficer::vfunction6()
{
	// MATCH-ONLY: a flag of this class at +0x30, not declared yet: giving the class its members
	// changes the size tAICaptain's constructor allocates, and so that function's recorded score.
	// HYPOTHESIS: the flag is a byte; only this store of it is known.
	reinterpret_cast<char *>(this)[0x30] = 1;
}

// FUNCTION: STARFLEETOP 0x0051b713
void tAITractorOfficer::vfunction7()
{
	// MATCH-ONLY: the flag that vfunction6 sets, not declared yet (see there).
	reinterpret_cast<char *>(this)[0x30] = 0;
}

// FUNCTION: STARFLEETOP 0x0051bb69
void tAITractorOfficer::vfunction2()
{
	// MATCH-ONLY: the request is found from its amount (4 bytes in, past the vftable pointer),
	// because a cast of this to tPriorityPowerRequest tests for null.
	float amount = reinterpret_cast<tPriorityPowerRequest *>(&field_0x4 - 1)->fn_00524109();
	// MATCH-ONLY: members of this class not declared yet (see vfunction6). HYPOTHESIS: their types;
	// whether the beam is on (+0x28), a flag handed to the tractor system (+0x29) and a float (+0x2c).
	char &active = reinterpret_cast<char *>(this)[0x28];
	if (amount > 0.0f || active)
	{
		tEntityShip *ship = (tEntityShip *)g_008e1060.fn_0042496f(fShipID);
		if (ship)
		{
			tTractorSystem *tractor = ship->field_ad4->vfunction75();
			if (tractor)
			{
				if (active == 1)
				{
					if (!(amount > 0.0f))
					{
						tractor->vfunction63();
						active = 0;
					}
				}
				else
				{
					if (!reinterpret_cast<char *>(this)[0x29])
						tractor->fn_00454803(0);
					else
						tractor->fn_00454803(1);
					tValue<long> *power = &tractor->field_c4;
					power->vfunction2((long)amount);
					tractor->vfunction62();
					active = 1;
					*reinterpret_cast<float *>(reinterpret_cast<char *>(this) + 0x2c) = 0.0f;
				}
			}
		}
	}
}

// FUNCTION: STARFLEETOP 0x0051bc19
float tAITractorOfficer::vfunction6_for_tExtraEnergyRequest()
{
	// MATCH-ONLY: a member of this class at +0x24, not declared yet (see vfunction6).
	// HYPOTHESIS: a float, as this slot returns it.
	return *reinterpret_cast<float *>(reinterpret_cast<char *>(this) + 0x24);
}
