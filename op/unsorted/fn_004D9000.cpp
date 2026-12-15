#include "unsorted/tWeaponMgr__tWeaponCreator.h"
#include "unsorted/tAntiDroneRack.h"

// FUNCTION: STARFLEETOP 0x004d97c2
void tAntiDroneRack::vfunction100()
{
	tBaseWeapon::vfunction100();
	field_480 = field_484;
	field_488 = field_48c;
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
