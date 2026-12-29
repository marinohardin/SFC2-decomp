// Unit:      unsorted/tDamageControlSystem_00438CEA.cpp
// Functions: 0x00438cea to 0x00438cea, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tDamageControlSystem.h"
#include "unsorted/tOfficerSystem.h"
#include "unsorted/tShieldGroup.h"
#include "unsorted/tShieldSystem.h"
#include "unsorted/tShipSystems.h"

// HYPOTHESIS: repairs the six shields for the elapsed time. The rate grows with the level of the
// system slot 91 returns, and by a half when the officer slot 82 returns has rank 5.
// FUNCTION: STARFLEETOP 0x00438cea
void tDamageControlSystem::fn_00438cea(float param_1)
{
	float rate = 0.18f;
	tIndividualShipSystem* system = (tIndividualShipSystem*)((tShipSystems*)field_2c)->vfunction92();
	if (system)
		rate = system->vfunction10() * 0.045f + 0.18f;
	tOfficerSystem* officer = (tOfficerSystem*)((tShipSystems*)field_2c)->vfunction83();
	if (officer && officer->vfunction101() == 5)
		rate += 0.5f;
	rate *= param_1;
	tShieldGroup* shields = (tShieldGroup*)((tShipSystems*)field_2c)->vfunction94();
	if (shields)
	{
		for (int i = 0; i < 6; i++)
		{
			tShieldSystem* shield = shields->fn_00441226(i);
			if (!shield)
				break;
			if (!shield->vfunction97() && shield->vfunction56() < shield->vfunction58())
				shield->vfunction91(4, 0);
			if (shield->vfunction97())
				shield->vfunction90(rate, 0);
		}
	}
}
