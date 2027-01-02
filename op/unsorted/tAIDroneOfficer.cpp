#include "unsorted/tAIDroneOfficer.h"
#include "Source/entity/entity_physical.h"
#include "unsorted/tObject_0096eca8.h"
#include "unsorted/fn_0090be9c_type.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tShipSystems.h"
#include "unsorted/tShuttleBaySystem.h"
#include "unsorted/tSensorGroupSystem.h"
#include "unsorted/fn_0090bed4_Object.h"
#include "unsorted/tAIData.h"

extern tEntityMgr g_008e1060;

#include "unsorted/c_00511881_Field10.h"




struct c_00511881_ShuttleBay : public tShuttleBaySystem
{
	bool fn_00450021();
};

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: shared shutdown callback registered at startup; its original name is unknown.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x00511596
void fn_00511596()
{
	atexit(fn_004bd431);
}

#include "Tiger/tvectormath.h"

// HYPOTHESIS: a global matrix at 0x0096d6a8; its original name is unknown.
// FUNCTION: STARFLEETOP 0x005115a7
tMatrix g_0096d6a8;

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

// FUNCTION: STARFLEETOP 0x00511881
void tAIDroneOfficer::vfunction2_for_tAIOfficer(int *param_1, int param_2)
{
	if (param_2 != -1 && g_0090be9c->fn_004105b4() <= fField0c)
	{
		tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.fn_0042496f(fShipID);
		tObject_0042496f *target = (tObject_0042496f *)g_008e1060.fn_0042496f(param_2);
		if (ship && !((tShipSystems *)ship->field_0xad4)->vfunction143() &&
			target && ((tPhysicalEntity *)target)->vfunction59() <= -1)
		{
			float dist = gObject_0096eca8.fn_00528fbc(fShipID, param_2);
			if (dist <= 150.0)
			{
				c_00511881_ShuttleBay *bay = (c_00511881_ShuttleBay *)((tShipSystems *)ship->field_0xad4)->vfunction89();
				if (bay)
				{
					if (bay->vfunction108() > 0 && dist < 120.0 && dist > 65.0)
					{
						if (!field_0x3fc)
						{
							int count = 0;
							if (fField10)
							{
								count = ((c_00511881_Field10 *)fField10)->fn_0052558c();
							}
							else if (ship->field_0xad4 && ((tShipSystems *)ship->field_0xad4)->vfunction85())
							{
								char val = *((char *)((tShipSystems *)ship->field_0xad4)->vfunction85() + 0x1d8);
								count = ((tSensorGroupSystem *)((tShipSystems *)ship->field_0xad4)->vfunction85())->fn_0043e351() - val;
							}
							tAIData *data = g_p0090bed4->fn_0052327e(param_2, 0);
							if (data && !data->field_1c && count >= 6)
							{
								float val;
								if (gObject_0096eca8.fn_00528fd1(field_0x43c, fShipID, param_2, 0.0f, &val))
								{
									*(int *)((char *)bay + 0x4c8) = 3;
									if (bay->fn_00450021())
										data->field_1c = 1;
								}
							}
						}
					}
					else
					{
						if (!field_0x3fc)
						{
							if (bay->vfunction109() > 0)
							{
								float val;
								if (gObject_0096eca8.fn_00528fd1(field_0x43c, fShipID, param_2, 0.0f, &val))
								{
									*(int *)((char *)bay + 0x4c8) = 1;
									bay->fn_00450021();
								}
							}
						}
					}
				}
			}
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
			return param_2->fn_00429220(fEntries[param_1].fIndex, param_3->field_0x0, val);
		}
	}
	return 0.0f;
}
