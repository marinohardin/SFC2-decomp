#include "unsorted/tAIDroneOfficer.h"
#include "unsorted/tObject_0096eca8.h"
#include "unsorted/fn_0090be9c_type.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tShipSystems.h"
#include "unsorted/tShuttleBaySystem.h"
#include "unsorted/tSensorGroupSystem.h"
#include "unsorted/fn_0090bed4_Object.h"
#include "unsorted/tAIData.h"

extern tEntityMgr g_008e1060;

struct c_00511881_Field10 : public tObject_00525270
{
	unsigned short fn_0052558c();
};

struct c_00511881_ShuttleBay : public tShuttleBaySystem
{
	bool fn_00450021();
};

struct c_00511881_Target
{
	virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
	virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
	virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12();
	virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16();
	virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20();
	virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
	virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28();
	virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32();
	virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36();
	virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40();
	virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
	virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48();
	virtual void v49(); virtual void v50(); virtual void v51(); virtual void v52();
	virtual void v53(); virtual void v54(); virtual void v55(); virtual void v56();
	virtual void v57(); virtual void v58();
	virtual int v59();
};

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

// FUNCTION: STARFLEETOP 0x00511881
void tAIDroneOfficer::vfunction2_for_tAIOfficer(int *param_1, int param_2)
{
	if (param_2 != -1 && g_0090be9c->fn_004105b4() <= fField0c)
	{
		tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.fn_0042496f(fShipID);
		tObject_0042496f *target = (tObject_0042496f *)g_008e1060.fn_0042496f(param_2);
		if (ship && !((tShipSystems *)ship->field_0xad4)->vfunction143() &&
			target && ((c_00511881_Target *)target)->v59() <= -1)
		{
			float dist = gObject_0096eca8.fn_00528fbc(fShipID, param_2);
			if (dist <= 300.0)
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
								if (gObject_0096eca8.fn_00528fd1(field_0x43c, fShipID, param_2, 0.0f, (float *)&param_2))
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
							if (bay->vfunction109() > 0 &&
								gObject_0096eca8.fn_00528fd1(field_0x43c, fShipID, param_2, 0.0f, (float *)&param_2))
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
