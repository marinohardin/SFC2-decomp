#include "unsorted/tAIDroneOfficer.h"

// FUNCTION: STARFLEETOP 0x005115b9
tAIDroneOfficer::tAIDroneOfficer(int aPowerParam, int aOfficerParam)
	: tAIWeaponOfficer(aPowerParam, aOfficerParam, 0x25, 0x2f)
{
	field_0x43c = 160.0f;
	for (int i = 0; i < fNumEntries; i++)
	{
		tObject_0042496f_weapon *weapon = fEntries[i].fWeapon;
		*((char *)weapon + 0x478) = 1;
		switch (*((unsigned char *)weapon + 0x471))
		{
		case 0:
			field_0x400[i] = 160.0f;
			break;
		case 1:
			field_0x400[i] = 240.0f;
			break;
		case 2:
			field_0x400[i] = 320.0f;
			break;
		default:
			field_0x400[i] = 0.0f;
			break;
		}
	}
}
