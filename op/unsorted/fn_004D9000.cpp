#include "unsorted/tWeaponMgr__tWeaponCreator.h"
#include "unsorted/tAntiDroneRack.h"

// FUNCTION: STARFLEETOP 0x004d97c2
void tAntiDroneRack::vfunction100()
{
	tBaseWeapon::vfunction100();
	field_480 = field_484;
	field_488 = field_48c;
}

// FUNCTION: STARFLEETOP 0x004d9836
// FUNCTION: STARFLEETOP 0x004d982c
tAntiDroneRack6 g_AntiDroneRack6_Creator;
