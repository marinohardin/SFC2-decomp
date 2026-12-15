// Unit:      unsorted/tAICloakOfficer.cpp
// Functions: 0x00514ad8 to 0x00514c16, 5 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tAICaptain.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tCloakSystem.h"

// FUNCTION: STARFLEETOP 0x00514bd7
void tAICloakOfficer::fn_00514bd7(char param_1)
{
	tEntityShip *ship = (tEntityShip *)((tEntityMgr *)&gObject_008e1060)->fn_0042496f(fShipID);
	if (ship)
	{
		tCloakSystem *cloak = ship->field_ad4->vfunction95();
		if (cloak)
		{
			if (param_1)
			{
				cloak->vfunction62();
			}
			else
			{
				cloak->vfunction63();
			}
		}
	}
}
