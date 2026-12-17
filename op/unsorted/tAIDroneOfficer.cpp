#include "unsorted/tAIDroneOfficer.h"
#include "unsorted/tObject_0096eca8.h"

struct c_00511aaa_Helper : public tObject_00429103
{
	float fn_00429220(int param_1, int param_2, float param_3);
};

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

// FUNCTION: STARFLEETOP 0x00511aaa
float tAIDroneOfficer::vfunction18(int8u param_1, tObject_00429103 *param_2, tObject_005142b3_entry *param_3)
{
	if (field_0x30 >= 0)
	{
		float val;
		if (gObject_0096eca8.fn_00528fd1(field_0x400[param_1], fShipID, field_0x30, param_3->field_0x10, &val)
			&& val < 0.5)
		{
			return ((c_00511aaa_Helper *)param_2)->fn_00429220(fEntries[param_1].fIndex, param_3->field_0x0, val);
		}
	}
	return 0.0f;
}
