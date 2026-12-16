#include "unsorted/tWeaponMgr__tWeaponCreator.h"

#include "unsorted/tPlasmaDRackTube.h"
#include "unsorted/tAntiDroneRack.h"
#include "unsorted/tNetMsg_kCreateSeeker.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tShipSystems.h"

extern tEntityMgr g_008e1060;

// HYPOTHESIS: sends the create message for a seeker the rack launches when it is armed and
// its float at +0x488 is not positive; the second argument is not read.
// FUNCTION: STARFLEETOP 0x004ea379
void tPlasmaDRackTube::fn_004ea379(int param_1, int param_2)
{
	// MATCH-ONLY: the dword at +0x478 lies in tPlasmaLauncher's unnamed padding.
	if (*(int *)&pad14c[0x478 - 0x14c] != 0 && field_488 <= 0.0f)
	{
		tNetMsg_kCreateSeeker msg;
		msg.field_04 = param_1;
		msg.field_08 = g_008e1060.mGetNextPlayerID();
		// MATCH-ONLY: the byte at +0xc4 lies in tBaseWeapon's unnamed padding.
		msg.field_0d = pad_6c[0xc4 - 0x6c];
		msg.field_0e = field_fc;
		msg.field_0c = 5;
		msg.field_10 = 10;
		msg.field_12 = vfunction140();
		gNetControl.mQueueMsg(&msg, 0xb, vfunction37(), 0.0);
	}
}

// HYPOTHESIS: the object at +0x2c is the owning ship's tShipSystems, as tAntiDroneRack's
// slot 134 casts it.
// FUNCTION: STARFLEETOP 0x004ea406
bool tPlasmaDRackTube::vfunction134()
{
	if (((tShipSystems *)field_2c)->vfunction4() == 0)
		return false;

	// MATCH-ONLY: the dword at +0x478 lies in tPlasmaLauncher's unnamed padding.
	return *(int *)&pad14c[0x478 - 0x14c] > 0 && field_10 > 0 && vfunction64() && field_488 <= 0.0f;
}

// FUNCTION: STARFLEETOP 0x004ea450
void tPlasmaDRackTube::vfunction100()
{
	tBaseWeapon::vfunction100();

	// MATCH-ONLY: +0x480, +0x484 and +0x490 lie in tPlasmaLauncher's unnamed padding.
	*(int *)&pad471[0x480 - 0x471] = *(int *)&pad471[0x484 - 0x471];
	field_488 = *(float *)&pad490[0];
}

// FUNCTION: STARFLEETOP 0x004ea472
float tAntiDroneRack::vfunction135(int param_1)
{
	return field_478 ? field_488 : field_480;
}

// FUNCTION: STARFLEETOP 0x004ea48c
void tPlasmaDRackTube::vfunction105(int param_1)
{
	tBaseWeapon::vfunction105(param_1);

	// MATCH-ONLY: tPlasmaLauncher types +0x470 as a bool and +0x494 as a float, and leaves +0x478
	// and +0x47c unnamed; this function uses all four as ints.
	*(int *)&field_470 = field_104 + 1;
	*(int *)&pad471[0x478 - 0x471] = *(int *)&field_494 * *(int *)&field_470;
	*(int *)&pad471[0x47c - 0x471] = *(int *)&pad471[0x478 - 0x471] * 2;
}

// FUNCTION: STARFLEETOP 0x004ea4d7
// FUNCTION: STARFLEETOP 0x004ea4cd
tPlasmaDRackTube12 g_0092f168;
