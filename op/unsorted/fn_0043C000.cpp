// Unit:      unsorted/fn_0043C000.cpp
// Functions: 0x0043c0f2 to 0x0043c547, 5 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// First: tEntity.h declares tNetMsg as a class, and the first declaration names the symbol.
#include "Source/network/NetMsgClass.h"
#include "unsorted/tHelmOfficerSystem.h"
#include "unsorted/tEntity.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tShipSystems.h"

// HYPOTHESIS: a helm officer's member under the class its callers use.
// FUNCTION: STARFLEETOP 0x0043c4e2
float fn_owner_slot79_result::fn_0043c4e2()
{
	tHelmOfficerSystem *helm = (tHelmOfficerSystem *)this;
	tEntityShip *ship = (tEntityShip *)helm->vfunction33();
	if (((tShipSystems *)ship->field_ad4)->vfunction44())
		return helm->field_cc;
	return 1.0f;
}

// FUNCTION: STARFLEETOP 0x0043c50f
float tHelmOfficerSystem::fn_0043c50f()
{
	float factor = 1.0f;
	switch (field_80)
	{
	case 4:
		factor = 0.5f;
		break;
	case 5:
		factor = 0.5f;
		break;
	case 2:
		factor = 1.1f;
		break;
	case 1:
		factor = 1.25f;
		break;
	}
	return factor * 0.15f;
}

// FUNCTION: STARFLEETOP 0x0043c547
float tHelmOfficerSystem::fn_0043c547()
{
	return field_b8 * field_c0 + field_c4 + field_bc;
}
