#include "unsorted/tAntiDroneRack.h"
#include "unsorted/fn_0040ce21_type.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tEntity_Weapon.h"
#include "unsorted/tSensorGroupSystem.h"
#include "unsorted/tShipSystems.h"
#include "unsorted/fn_004e2b02_ship_type.h"

void fn_0040e9df(long *value, tSFCStream &s, unsigned char mode, char *name);
void fn_0040eac3(unsigned char *value, tSFCStream &s, unsigned char mode, char *name);
void fn_0040eb35(float *value, tSFCStream &s, unsigned char mode, char *name);

extern unsigned char g_00855ae4[];
extern unsigned char g_00855ae8[];
extern tEntityMgr g_008e1060;

// HYPOTHESIS: the table passed with its entry count, of the same kind as tPhaserBank's tables.
extern const float g_00855aec[];

// HYPOTHESIS: the member of the 0x148 object that 0x004d6fd4 is, declared as its unit
// defines it.
void __fastcall fn_004d6fd4(fn_004d77ec_type* table);

// HYPOTHESIS: declared as the symbol table has 0x0050bfaa. The original loads the 0x148 object
// into ecx before this call, so it is probably a member of that object.
void fn_0050bfaa(void);

// FUNCTION: STARFLEETOP 0x004d8c78
tAntiDroneRack::tAntiDroneRack(int param_1, fn_004e1e99_arg* param_2)
	: tBaseWeapon(param_1)
{
	static fn_0040ce21_type marker("Star Wars defense system online!  Wait, that's the wrong space-opera!");
	fWeaponType = param_2->field_00;
	field_100 = param_2->field_04;
	field_104 = param_2->field_08;
	field_108 = param_2->field_0c;
	field_470 = field_104 + 1;
	field_478 = field_490 = 6;
	if (param_2->field_00 == 58)
		field_478 = field_490 = 12;
	else if (param_2->field_00 == 59)
		field_478 = field_490 = 30;
	field_47c = field_490 * field_470 * 2;
	field_18 = fn_00453c60("ADD", 31000, 0);
	field_4a0 = 0;
	field_495 = 0;
	field_488 = field_48c = 0.03125f;
	field_484 = 1.0f;
	field_494 = 2;
	field_480 = 1.0f;
	field_498 = 0.0;
	vfunction148();
}

// FUNCTION: STARFLEETOP 0x004d8dab
unsigned tAntiDroneRack::mStreamOutSystemSpecificData(tSFCStream &s, unsigned int aFlags, unsigned int mode)
{
	static fn_0040ce21_type marker("tAntiDroneRack::mStreamOutSystemSpecificData");

	aFlags = tBaseWeapon::mStreamOutSystemSpecificData(s, aFlags, mode);
	// MATCH-ONLY: keep the two flag checks separate; VC6 folds a logical OR to one mask.
	if ((aFlags & 8) > 0)
		goto streamFields;
	if ((aFlags & 0x80) <= 0)
		return aFlags;

streamFields:
	aFlags = vfunction24((int)&s, aFlags, mode);
	fn_0040e9df(&field_470, s, mode, "fNumberOfRacks");
	fn_0040e9df(&field_478, s, mode, "fNumberLoaded");
	fn_0040e9df(&field_47c, s, mode, "fReloads");
	fn_0040eb35(&field_480, s, mode, "fTurnTimeLeftForReload");
	fn_0040eb35(&field_484, s, mode, "fDefaultTurnTimeForReload");
	fn_0040e9df(&field_490, s, mode, "fCapacity");
	fn_0040eac3(&field_494, s, mode, "fReloadMultiple");
	return aFlags;
}

// FUNCTION: STARFLEETOP 0x004d8ea1
void tAntiDroneRack::vfunction102()
{
	if (field_478 > vfunction106() * field_490)
		field_478 = vfunction106() * field_490;
}

// HYPOTHESIS: param_2 is the target entity; the int at +0x1bc of a weapon entity is its weapon
// type. param_3 is unused.
// FUNCTION: STARFLEETOP 0x004d8eda
float tAntiDroneRack::vfunction114(unsigned char param_1, int param_2, int param_3)
{
	tEntity *target = (tEntity *)param_2;
	if (!target || param_1 >= 4)
		return 0.0f;

	tEntityShip *ship = (tEntityShip *)g_008e1060.fn_0042496f(target->fID);
	// HYPOTHESIS: the field is read as an int; tEntity_Weapon declares it as four chars.
	int *type = (int *)((tEntity_Weapon *)target)->field_0x1bc;
	if (!((target->fClassification & 4) && *type >= 37 && *type <= 46 && *type != 40) &&
		(!ship || !ship->fn_00419c87()))
		return 0.0f;

	return g_00855ae4[param_1] * g_00855ae8[param_1] * (1.0 / 6);
}

// FUNCTION: STARFLEETOP 0x004d8f59
float tAntiDroneRack::vfunction118(unsigned char param_1)
{
	if (param_1 >= 4)
		return 0.0f;
	return g_00855ae8[param_1];
}

// FUNCTION: STARFLEETOP 0x004d8f7f
void tAntiDroneRack::vfunction148()
{
	// MATCH-ONLY: the cast passes the 0x148 object in ecx to the symbol the table names.
	((void (__fastcall*)(fn_004e2895_field148_type*))fn_0050bfaa)(&field_148);
	// MATCH-ONLY: the cast; 0x004d6fd4 is claimed as a __fastcall free function.
	fn_004d6fd4((fn_004d77ec_type*)&field_148);
	field_148.fn_004d6f22(g_00855aec, 4);
}

// HYPOTHESIS: the answers are the status codes of 0x004d87e3; 1 is too near and 2 too far.
// FUNCTION: STARFLEETOP 0x004d8fa4
int tAntiDroneRack::vfunction136(char param_1)
{
	fn_004e2b02_ship_type *owner = (fn_004e2b02_ship_type*)vfunction33();
	int status = fn_004d87e3(0);
	if (status != 0x200)
		return status;
	if (!vfunction134())
		return 8;

	// HYPOTHESIS: the object at 0x2c is the owner's tShipSystems, whose slot 85 is the sensors.
	tSensorGroupSystem *sensors = (tSensorGroupSystem *)((tShipSystems *)field_2c)->vfunction85();
	if ((!sensors || sensors->field_18c) && fTarget != -1)
	{
		if (owner && owner->vfunction32())
			return 0x100;

		float distance = g_008e1060.mGetDistanceFromEntities((const tEntity *)vfunction33(), vfunction34());
		if (distance < 10.0f)
			return 1;
		if (distance > 40.0f)
			return 2;

		tEntityShip *ship = (tEntityShip *)g_008e1060.fn_0042496f(vfunction34()->fID);
		tEntity *target = vfunction34();
		if (target && (target->fClassification & 4))
		{
			// HYPOTHESIS: the field is read as an int, as in 0x004d8eda.
			int type = *(int *)((tEntity_Weapon *)target)->field_0x1bc;
			if (type >= 37 && type <= 46 && type != 40)
				return 0;
		}
		if (ship && ship->fn_00419c87())
			return 0;
	}
	return 0x40;
}

// FUNCTION: STARFLEETOP 0x004d90b9
float tAntiDroneRack::vfunction79()
{
	if (!vfunction106())
	{
		fFourthCharge = 0.0f;
		fThirdCharge = 0.0f;
		fSecondCharge = 0.0f;
		field_3c = 0.0f;
		return 0.0f;
	}

	if (field_478 > 0)
	{
		long loaded = field_478;
		long capacity = field_490;
		if (loaded < capacity)
		{
			field_3c = (float)loaded / capacity;
			loaded = 0;
		}
		else
		{
			loaded -= capacity;
			field_3c = 1.0f;
		}

		if (loaded < capacity)
		{
			fSecondCharge = (float)loaded / capacity;
			loaded = 0;
		}
		else
		{
			loaded -= capacity;
			fSecondCharge = 1.0f;
		}

		if (loaded < capacity)
		{
			fThirdCharge = (float)loaded / capacity;
			loaded = 0;
		}
		else
		{
			loaded -= capacity;
			fThirdCharge = 1.0f;
		}

		fFourthCharge = loaded < capacity ? (float)loaded / capacity : 1.0f;
		return field_3c;
	}

	return field_3c = fSecondCharge = fThirdCharge = fFourthCharge =
		(1.0 - field_480 / field_484) * field_38;
}
