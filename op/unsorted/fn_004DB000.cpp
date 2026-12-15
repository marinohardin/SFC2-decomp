#include "unsorted/tWeaponMgr__tWeaponCreator.h"
#include "unsorted/tDroneRack.h"

// FUNCTION: STARFLEETOP 0x004db65f
void tDroneRack::vfunction100()
{
	tBaseWeapon::vfunction100();
	float* reload = field_484;
	int count = 4;
	do {
		*reload++ = field_4b4;
	} while (--count);
}

// FUNCTION: STARFLEETOP 0x004db85d
// FUNCTION: STARFLEETOP 0x004db853
tDroneRackA_Creator g_DroneRackA_Creator;
