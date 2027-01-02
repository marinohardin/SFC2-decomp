//	tTRBeam.cpp: tTRBeam's functions (original file unknown).
#include "unsorted/tTRBeam.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/fn_0090be9c_type.h"
#include "unsorted/fn_004e2b02_ship_type.h"
#include "unsorted/tObject_0092deb4.h"

extern tEntityMgr g_008e1060;

// The beam's six range limits, handed to fn_004d6f22 with their count; 0x004eb5a7 compares the
// range with them as floats.
extern const float g_008575e8[];

// 0x004d6fd4 and 0x0050bfaa get the object at 0x148 in ecx, under the signatures their claim
// and the symbol table give them.
void __fastcall fn_004d6fd4(fn_004d77ec_type* table);
void fn_0050bfaa(void);

// Two byte tables, a row of six for each roll and a column for each range limit; the first is
// used when fWeaponType is 0x21.
extern unsigned char g_008575a0[];
extern unsigned char g_008575c4[];

#include "unsorted/fn_0040ce21_type.h"

// FUNCTION: STARFLEETOP 0x004eb3e3
unsigned tTRBeam::mStreamOutSystemSpecificData(tSFCStream &s, unsigned int aFlags, unsigned int mode)
{
	static fn_0040ce21_type marker("tTRBeam::mStreamOutSystemSpecificData");
	return tBaseWeapon::mStreamOutSystemSpecificData(s, aFlags, mode);
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004eb427 _$E3

// HYPOTHESIS: clears the object at 0x148 and fills it from the beam's single table, as
// tPhaserXBank's 0x004e558a does.
// FUNCTION: STARFLEETOP 0x004eb428
void tTRBeam::vfunction148()
{
	// MATCH-ONLY: the cast passes the object in ecx to the symbol the table names.
	((void (__fastcall*)(fn_004e2895_field148_type*))fn_0050bfaa)(&field_148);
	fn_004d6fd4((fn_004d77ec_type*)&field_148);
	field_148.fn_004d6f22(g_008575e8, 6);
}

// FUNCTION: STARFLEETOP 0x004eb44d
int tTRBeam::vfunction133()
{
	field_f4 = g_008e1060.mGetDistanceFromEntities((tEntity*)vfunction33(), vfunction34());
	if (field_f4 < 250.0f)
		return 0;
	return 1;
}

// The beam's own constants: 6.0, 3.0 and 3.0, then 4.0, 2.0 and 2.0 for the weapon whose
// fWeaponType is 0x21.
extern const float g_007a94d0;
extern const float g_007a94d4;
extern const float g_007a94d8;
extern const float g_007a94dc;
extern const float g_007a94e0;
extern const float g_007a94e4;

// FUNCTION: STARFLEETOP 0x004eb487
void tTRBeam::vfunction65(char param_1)
{
	field_fc = param_1;
	if (fWeaponType != 0x21)
	{
		field_38 = g_007a94d0;
		fMainWeaponPowerRequest = g_007a94d4;
	}
	else
	{
		field_38 = g_007a94dc;
		fMainWeaponPowerRequest = g_007a94e0;
	}
	vfunction124(fHolding);
}

// FUNCTION: STARFLEETOP 0x004eb4cd
void tTRBeam::vfunction124(int param_1)
{
	float rest = (4 - param_1) * fMainWeaponPowerRequest;
	fHolding = param_1;
	// MATCH-ONLY: the (float) cast keeps the member's address in a register for both reads.
	vfunction71((float)(fMainWeaponPowerRequest * 0.5f) * param_1);
	field_34 = rest;
}

// FUNCTION: STARFLEETOP 0x004eb517
float tTRBeam::vfunction143(char param_1, unsigned char param_2)
{
	// HYPOTHESIS: param_2 (ret 8) is unused, as in tPhaserA's override.
	if (param_1 == -1 || (param_1 < fHolding && param_1 < vfunction106()))
	{
		if (fWeaponType != 0x21)
			return g_007a94d4;
		return g_007a94e0;
	}
	return 0.0f;
}

// FUNCTION: STARFLEETOP 0x004eb55f
float tTRBeam::vfunction142(char param_1, unsigned char param_2)
{
	// HYPOTHESIS: param_2 (ret 8) is unused, as in vfunction143.
	if (param_1 == -1 || (param_1 < fHolding && param_1 < vfunction106()))
	{
		if (fWeaponType != 0x21)
			return g_007a94d8;
		return g_007a94e4;
	}
	return 0.0f;
}

// The frame-time scale, as this class's 0x004eb7f9 declares it.
extern double g_00799f68;

// HYPOTHESIS: a flag under which each shot is reported through 0x004d8916, as in
// tPhaserB's 0x004e4e50.
extern bool g_0092eabd;
void fn_004d8916(int param_1, int param_2, float param_3, int param_4, int param_5);

// HYPOTHESIS: returns the damage of a shot, as tPhaserB's 0x004e4e50 does; field_100 lowers the
// roll, and at 2 also shortens the range unless field_fc is 1.
// FUNCTION: STARFLEETOP 0x004eb5a7
int tTRBeam::fn_004eb5a7()
{
	fn_0090be9c_type* source = g_0090be9c;
	int roll = (int)(source->vfunction7() * g_00799f68 / source->field_20);
	float range = ((fn_004e20f4_field2c_type*)field_2c)->vfunction108(field_f4, 0);
	int step = ((fn_004e20f4_field2c_type*)field_2c)->vfunction110(0) + 1 + roll;
	fn_004e5958_slot78_type* slot78 = ((fn_004e20f4_field2c_type*)field_2c)->vfunction78();
	if (step > 1 && slot78 != 0 && slot78->vfunction100() == 5)
		step--;
	if (vfunction35() && !gObject_0092deb4->vfunction57() && gObject_0092deb4->vfunction27() == 0 && step > 1)
		step--;
	int column = 0;
	switch (field_100)
	{
	case 1:
		step--;
		if (step < 0)
			step = 0;
		break;
	case 2:
		step--;
		if (step < 0)
			step = 0;
		if (field_fc != 1)
		{
			range -= 10.0f;
			if (range < 10.0f)
				range = 10.0f;
		}
		break;
	}
	if (step > 6)
		return 0;
	while (range >= g_008575e8[column])
	{
		column++;
		if (column >= 6)
			return 0;
	}
	int damage;
	int row = step - 1;
	if (fWeaponType != 0x21)
		damage = g_008575c4[row * 6 + column];
	else
		damage = g_008575a0[row * 6 + column];
	if (g_0092eabd)
	{
		fn_004e2b02_ship_type* ship = (fn_004e2b02_ship_type*)vfunction33();
		int shipID = -1;
		if (ship != 0)
			shipID = ship->field_1c;
		// MATCH-ONLY: the cast; 0x004d8916 is claimed with its text parameter as an int.
		fn_004d8916(shipID, fTarget, field_f4, damage, (int)"PhaserA");
	}
	// HYPOTHESIS: the entity is read as the ship type whose slot 31 (offset 0x7c) is the test.
	fn_004e2b02_ship_type* target = (fn_004e2b02_ship_type*)g_008e1060.fn_0042496f(fTarget);
	if (target != 0 && target->vfunction32())
		damage = vfunction101(damage, fTarget);
	return damage;
}

// FUNCTION: STARFLEETOP 0x004eb76a
float tTRBeam::vfunction118(unsigned char param_1)
{
	if (fWeaponType != 0x21)
		return g_008575c4[param_1];
	return g_008575a0[param_1];
}

// 1/6, as the other weapons' units declare it.
extern float g_0079bc20;

// FUNCTION: STARFLEETOP 0x004eb79a
float tTRBeam::vfunction114(unsigned char param_1, int param_2, int param_3)
{
	// HYPOTHESIS: param_2 is unused, as in tPhaserA's override.
	if (param_1 >= 6)
		return 0.0f;
	float total = 0.0f;
	for (int i = param_3; i < 6; i++)
	{
		if (fWeaponType != 0x21)
			total += g_008575c4[i * 6 + param_1];
		else
			total += g_008575a0[i * 6 + param_1];
	}
	return total * g_0079bc20;
}
