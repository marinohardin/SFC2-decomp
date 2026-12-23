//	tPlasmaDRackTube.cpp: tPlasmaDRackTube, the plasma-D rack.
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)

#include "unsorted/tPlasmaDRackTube.h"
#include "unsorted/fn_0040ce21_type.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tEntity_Weapon.h"
#include "unsorted/tIndividualShipSystem.h"

extern tEntityMgr g_008e1060;

void fn_0040e9df(long *value, tSFCStream &s, unsigned char mode, char *name);
void fn_0040eac3(unsigned char *value, tSFCStream &s, unsigned char mode, char *name);
void fn_0040eb35(float *value, tSFCStream &s, unsigned char mode, char *name);

// The marker string and most of the values are tAntiDroneRack's constructor's.
// MATCH-ONLY: the casts into the padding members the header explains.
// FUNCTION: STARFLEETOP 0x004e9aff
tPlasmaDRackTube::tPlasmaDRackTube(int param_1, fn_004e1e99_arg* param_2)
	: tBaseWeapon(param_1)
{
	static fn_0040ce21_type marker("Star Wars defense system online!  Wait, that's the wrong space-opera!");
	fWeaponType = param_2->field_00;
	field_100 = param_2->field_04;
	field_104 = param_2->field_08;
	field_108 = param_2->field_0c;
	*(int *)&field_470 = field_104 + 1;
	*(int *)&pad471[0x478 - 0x471] = field_494 = 4;
	*(int *)&pad471[0x47c - 0x471] = field_494 * *(int *)&field_470 * 2;
	field_18 = fn_00453c60("PlaD", 31000, 0);
	field_4a8 = 0;
	field_499 = 0;
	*(float *)&pad490[0] = 0.03125f;
	field_488 = 0.0f;
	field_48c = *(float *)&pad490[0];
	*(float *)&pad471[0x484 - 0x471] = 1.0f;
	field_498 = 2;
	*(float *)&pad471[0x480 - 0x471] = 1.0f;
	field_4a0 = 0.0;
}

// MATCH-ONLY: the casts; most of the fields it streams lie in the class's padding members.
// FUNCTION: STARFLEETOP 0x004e9c07
unsigned tPlasmaDRackTube::mStreamOutSystemSpecificData(tSFCStream &s, unsigned int aFlags, unsigned int mode)
{
	static fn_0040ce21_type marker("tPlasmaDRackTube::mStreamOutSystemSpecificData");

	aFlags = tBaseWeapon::mStreamOutSystemSpecificData(s, aFlags, mode);
	// MATCH-ONLY: keep the two flag checks separate; VC6 folds a logical OR to one mask.
	if ((aFlags & 8) > 0)
		goto streamFields;
	if ((aFlags & 0x80) <= 0)
		return aFlags;

streamFields:
	aFlags = vfunction24((int)&s, aFlags, mode);
	fn_0040e9df((long *)&field_470, s, mode, "fNumberOfRacks");
	fn_0040e9df((long *)&pad471[0x478 - 0x471], s, mode, "fNumberLoaded");
	fn_0040e9df((long *)&pad471[0x47c - 0x471], s, mode, "fReloads");
	fn_0040eb35((float *)&pad471[0x480 - 0x471], s, mode, "fTurnTimeLeftForReload");
	fn_0040eb35((float *)&pad471[0x484 - 0x471], s, mode, "fDefaultTurnTimeForReload");
	fn_0040e9df((long *)&field_494, s, mode, "fCapacity");
	fn_0040eac3((unsigned char *)&field_498, s, mode, "fReloadMultiple");
	return aFlags;
}

// HYPOTHESIS: caps the count at +0x478 at the bank count times the int at +0x494.
// MATCH-ONLY: the casts; +0x478 lies in the class's padding members.
// FUNCTION: STARFLEETOP 0x004e9cfd
void tPlasmaDRackTube::vfunction102()
{
	if (*(int *)&pad471[0x478 - 0x471] > vfunction106() * *(int *)&field_494)
		*(int *)&pad471[0x478 - 0x471] = vfunction106() * *(int *)&field_494;
}

// HYPOTHESIS: sets the four charges to show the rack's state: the fraction of the reload time
// gone while empty, else each bank's share of the loaded count.
// MATCH-ONLY: the casts into the class's padding members, and the count read again for
// the local after the test.
// FUNCTION: STARFLEETOP 0x004e9dcf
float tPlasmaDRackTube::vfunction79()
{
	if (!vfunction106())
	{
		field_3c = fSecondCharge = fThirdCharge = fFourthCharge = 0.0f;
		return 0.0f;
	}

	if (*(int *)&pad471[0x478 - 0x471] > 0)
	{
		int loaded = *(int *)&pad471[0x478 - 0x471];
		int capacity = *(int *)&field_494;
		if (loaded < capacity)
		{
			field_3c = (float)loaded / (float)capacity;
			loaded = 0;
		}
		else
		{
			field_3c = 1.0f;
			loaded -= capacity;
		}
		if (loaded < capacity)
		{
			fSecondCharge = (float)loaded / (float)capacity;
			loaded = 0;
		}
		else
		{
			fSecondCharge = 1.0f;
			loaded -= capacity;
		}
		if (loaded < capacity)
		{
			fThirdCharge = (float)loaded / (float)capacity;
			loaded = 0;
		}
		else
		{
			fThirdCharge = 1.0f;
			loaded -= capacity;
		}
		fFourthCharge = loaded < capacity ? (float)loaded / (float)capacity : 1.0f;
		return field_3c;
	}
	return field_3c = fSecondCharge = fThirdCharge = fFourthCharge =
		(1.0 - *(float *)&pad471[0x480 - 0x471] / *(float *)&pad471[0x484 - 0x471]) * field_38;
}

// HYPOTHESIS: param_2 is the target entity; 8 for a weapon entity of kind 0x25 to 0x2e (not 0x28)
// or for a ship that fn_00419c87 accepts.
// FUNCTION: STARFLEETOP 0x004e9d36
float tPlasmaDRackTube::vfunction114(unsigned char param_1, int param_2, int param_3)
{
	tEntity *target = (tEntity *)param_2;
	if (!target || param_1 >= 70)
		return 0.0f;

	tEntityShip *ship = (tEntityShip *)g_008e1060.fn_0042496f(target->fID);
	if (target->fClassification & 4)
	{
		int kind = *(int *)((tEntity_Weapon *)target)->field_0x1bc;
		if (kind >= 0x25 && kind <= 0x2e && kind != 0x28)
			return 8.0f;
	}
	if (ship && ship->fn_00419c87())
		return 8.0f;
	return 0.0f;
}

// FUNCTION: STARFLEETOP 0x004e9d8f
float tPlasmaDRackTube::vfunction118(unsigned char param_1)
{
	if (param_1 >= 70)
		return 0.0f;
	return 8.0f;
}

// HYPOTHESIS: the member of the 0x148 object that 0x004d6fd4 is, declared as its unit
// defines it.
void __fastcall fn_004d6fd4(fn_004d77ec_type* table);

// HYPOTHESIS: declared as the symbol table has 0x0050bfaa. The original loads the 0x148 object
// into ecx for this call, so it is probably a member of that object.
void fn_0050bfaa(void);

// HYPOTHESIS: clears the object at 0x148 and fills it with no table and a count of 70, the
// bound vfunction118 tests.
// FUNCTION: STARFLEETOP 0x004e9da7
void tPlasmaDRackTube::vfunction148()
{
	// MATCH-ONLY: the cast of the function; it passes the 0x148 object in ecx and keeps the
	// symbol table's name.
	((void (__fastcall*)(fn_004e2895_field148_type*))fn_0050bfaa)(&field_148);
	// MATCH-ONLY: the cast; 0x004d6fd4 is claimed as a __fastcall free function.
	fn_004d6fd4((fn_004d77ec_type*)&field_148);
	field_148.fn_004d6f22(0, 70);
}

// FUNCTION: STARFLEETOP 0x004e9dc9
int tPlasmaDRackTube::vfunction136(char param_1)
{
	return 0x20;
}
