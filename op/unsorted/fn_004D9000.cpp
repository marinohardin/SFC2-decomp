#include "unsorted/tWeaponMgr__tWeaponCreator.h"
#include "unsorted/tAntiDroneRack.h"
#include "unsorted/tShipSystems.h"
#include "unsorted/tEntityShip.h"

// HYPOTHESIS: the object at +0x2c is the owning ship's tShipSystems, as tESG2 casts it.
// FUNCTION: STARFLEETOP 0x004d976a
bool tAntiDroneRack::vfunction134()
{
	if (((tShipSystems *)field_2c)->vfunction4() == 0)
		return false;

	return field_478 > 0 && field_10 > 0 && vfunction106() > 0 && vfunction64() && field_488 <= 0.0f;
}

// FUNCTION: STARFLEETOP 0x004d97c2
void tAntiDroneRack::vfunction100()
{
	tBaseWeapon::vfunction100();
	field_480 = field_484;
	field_488 = field_48c;
}

// FUNCTION: STARFLEETOP 0x004d97e4
float tTractorSystem::vfunction74(float param_1, float param_2)
{
	return param_1;
}

// FUNCTION: STARFLEETOP 0x004d97eb
void tAntiDroneRack::vfunction105(int param_1)
{
	tBaseWeapon::vfunction105(param_1);
	field_470 = field_104 + 1;
	int iVar2 = field_490 * field_470;
	field_47c = iVar2 * 2;
	field_478 = iVar2;
}

// FUNCTION: STARFLEETOP 0x004d9836
// FUNCTION: STARFLEETOP 0x004d982c
tAntiDroneRack6 g_AntiDroneRack6_Creator;
