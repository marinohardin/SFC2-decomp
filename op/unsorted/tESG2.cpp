// Unit:      unsorted/tESG2.cpp
// Functions: 0x004dc7e3 to 0x004dccce, 13 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tESG2.h"
#include "unsorted/tShipSystems.h"
#include "unsorted/tValueBase.h"
#include "unsorted/tEntity.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tAIHelmOfficer.h"
#include "unsorted/tIndividualShipSystem.h"
#include "unsorted/tScrollText_Base.h"
#include "unsorted/fn_004e2b02_ship_type.h"

extern tEntityMgr g_008e1060;

// FUNCTION: STARFLEETOP 0x004dc7e3
float tESG2::vfunction143(char param_1, unsigned char param_2)
{
	// HYPOTHESIS: field_2c is the ship's tShipSystems, as in vfunction80.
	float amount = ((tShipSystems *)field_2c)->vfunction138();
	tMinMaxFloat *level = ((tShipSystems *)field_2c)->vfunction131();
	tMinMaxFloat *rate = ((tShipSystems *)field_2c)->vfunction126();
	if (*level == level->get_m1c())
		return 0.0f;
	return *rate * amount;
}

// FUNCTION: STARFLEETOP 0x004dc834
float tESG2::vfunction135(unsigned char param_1)
{
	if (((tShipSystems *)field_2c)->vfunction132() > 1.0f)
		return field_480[param_1];
	tMinMaxFloat *rate = ((tShipSystems *)field_2c)->vfunction126();
	if (*rate == 0.0f)
		return 1000.0f;
	float r = *rate;
	float result = (1.0f / r) * ((tShipSystems *)field_2c)->vfunction134();
	if (result > field_480[param_1])
		return result;
	return field_480[param_1];
}

// HYPOTHESIS: the object at field_2c is the ship's tShipSystems: the slots used through it
// match that class's virtuals, and the slot at offset 0x200 takes a float there.
// FUNCTION: STARFLEETOP 0x004dc8b4
void tESG2::vfunction80()
{
	tBaseWeapon::vfunction80();
	((tShipSystems *)field_2c)->vfunction129(field_38);
}

// HYPOTHESIS: a table of five bytes per row of vfunction151, indexed by a count of 2 to 5.
extern unsigned char g_00856303[];

// 1.5 * 2^23: adding it rounds a float and leaves the integer in the low mantissa bits.
static const float kFloatToInt = 12582912.0f;	// 0x007a6d90

// HYPOTHESIS: the rounded sum is a union. A float read through a short pointer moves the
// table byte's conversion from the stack slot of result ([ebp-4]) to that of power ([ebp+8]).
// FUNCTION: STARFLEETOP 0x004dc8d0
float tESG2::vfunction114(unsigned char param_1, int param_2, int param_3)
{
	float result = 0.0f;
	if (param_1 <= field_4b0[0])
	{
		float power = ((tShipSystems *)field_2c)->vfunction132();
		int row = vfunction151();
		int count = vfunction106();
		for (int i = 0; i < count; i++)
		{
			if (power <= 0.0f)
				break;
			if (field_480[i] < 1e-07f)
			{
				int n;
				if (power > 5.0f)
				{
					power -= 5.0f;
					n = 5;
				}
				else
				{
					union { float f; short s; } round;
					round.f = kFloatToInt + power;
					n = round.s;
					power = 0.0f;
				}
				if (n > 1)
					result += g_00856303[n + row * 5];
			}
		}
		if (count > 0)
			result /= count;
	}
	return result;
}

// Slots 116 and 118 both hold this address in the vtable.
// FUNCTION: STARFLEETOP 0x004dc9a9
float tESG2::vfunction116(unsigned char param_1)
{
	return vfunction114(param_1, 0, 0);
}

// FUNCTION: STARFLEETOP 0x004dc9bc
int tESG2::vfunction151()
{
	int result = 3;
	if ((field_fc & 4u) > 0)
		result = 2;
	else if ((field_fc & 2u) > 0)
		result = 1;
	else if ((field_fc & 1u) > 0)
		result = 0;
	return result;
}

// FUNCTION: STARFLEETOP 0x004dc9df
int tESG2::fn_004dc9df()
{
	int result = -1;
	if (field_470[0] != -1 && field_4b0[0] > result)
		result = field_4b0[0];
	if (field_470[1] != -1 && field_4b0[1] > result)
		result = field_4b0[1];
	return result;
}

// FUNCTION: STARFLEETOP 0x004dca0e
void tESG2::vfunction153(int param_1)
{
	if (param_1 >= 0 && param_1 < 4)
	{
		field_fc &= 0xf8;
		if (param_1 == 0)
			field_fc |= 1;
		else if (param_1 == 1)
			field_fc |= 2;
		else if (param_1 == 2)
			field_fc |= 4;
		else if (param_1 == 3)
			field_fc |= 0;
	}
}

// FUNCTION: STARFLEETOP 0x004dca50
int tESG2::vfunction150()
{
	int result = 5;
	// HYPOTHESIS: field_fc holds unsigned bits; the cast stops the top bit's test being widened.
	if (((unsigned char)field_fc & 0x80u) > 0)
		result = 4;
	else if ((field_fc & 0x40u) > 0)
		result = 3;
	else if ((field_fc & 0x20u) > 0)
		result = 2;
	else if ((field_fc & 0x10u) > 0)
		result = 1;
	return result;
}

// FUNCTION: STARFLEETOP 0x004dca7d
void tESG2::vfunction152(int param_1)
{
	if (param_1 >= 1 && param_1 <= 5)
	{
		field_fc &= 0x0f;
		if (param_1 == 1)
			field_fc |= 0x10;
		else if (param_1 == 2)
			field_fc |= 0x20;
		else if (param_1 == 3)
			field_fc |= 0x40;
		else if (param_1 == 4)
			field_fc |= 0x80;
		else if (param_1 == 5)
			field_fc |= 0;
	}
}

// HYPOTHESIS: declared as the symbol table has them and as tPhaserB.cpp calls them.
void __fastcall fn_004d6fd4(fn_004d77ec_type* table);
void fn_0050bfaa(void);

// FUNCTION: STARFLEETOP 0x004dcaca
void tESG2::vfunction148()
{
	// MATCH-ONLY: the cast passes the 0x148 object in ecx to the symbol the table names.
	((void (__fastcall*)(fn_004e2895_field148_type*))fn_0050bfaa)(&field_148);
	// MATCH-ONLY: the cast; 0x004d6fd4 is claimed as a __fastcall free function.
	fn_004d6fd4((fn_004d77ec_type*)&field_148);
	int mode = vfunction151();
	for (int i = 0; i < 4; i++)
	{
		vfunction153(i);
		field_4f4[i] = vfunction154();
	}
	vfunction153(mode);
	field_148.fn_004d6f22(field_4f4, 4);
}

// HYPOTHESIS: one of the scrolling texts, as in fn_0050B000.cpp; the exe gives no name.
extern tScrollText_Base* g_0096908c;
// HYPOTHESIS: the colour of the warning's text.
extern const unsigned char g_007a6d94[];

// HYPOTHESIS: as vfunction149, but fires at the current target and, with param_1, up to five
// times; the other returns are status values.
// FUNCTION: STARFLEETOP 0x004dcb48
int tESG2::vfunction136(char param_1)
{
	int count = 0;
	int result = 0x200;
	do
	{
		fn_004e2b02_ship_type* ship = (fn_004e2b02_ship_type*)vfunction33();
		if (ship == 0 || g_00967af4->vfunction4())
		{
			int id = ((vfunction33_result*)((tShipSystems *)field_2c)->vfunction108())->field_1c;
			if (((tObject_00525081 *)&g_008e1060)->fn_00525081() == id)
				g_0096908c->vfunction5("ESGWarning", 0, (long)g_007a6d94, 0.25f);
			return 0x20;
		}
		if (field_68 > 0.0f || vfunction140() == 5)
		{
			result = 0x20;
			break;
		}
		if (ship->vfunction32())
		{
			result = 0x100;
			break;
		}
		if (!vfunction134())
		{
			result = 8;
			break;
		}
		fn_owner_slot79_result* helm = (fn_owner_slot79_result*)((tShipSystems *)field_2c)->vfunction80();
		if (helm != 0 && helm->fn_0043c019())
		{
			result = 1;
			break;
		}
		int i = 0;
		int n = vfunction106();
		for (; i < n; i++)
		{
			if (field_480[i] < 1e-07f)
			{
				field_480[i] = 0.0f;
				field_4c8 = i;
				fn_004dcdde(i, fTarget);
				result = 0;
				field_4c0 = 0;
				if (!param_1)
					break;
			}
		}
		count++;
	} while (param_1 && count < 5);
	field_4c0 = 1;
	return result;
}

// HYPOTHESIS: fires the charged banks, one or (with param_2) all of them; 0x200 and 0x20 are
// status values, 0 is success or not ready.
// FUNCTION: STARFLEETOP 0x004dccce
int tESG2::vfunction149(int param_1, char param_2)
{
	int result = 0x200;
	if (vfunction33() == 0 || g_00967af4->vfunction4())
	{
		tID id = ((tEntity *)((tShipSystems *)field_2c)->vfunction108())->fID;
		// MATCH-ONLY: the cast to tObject_00525081; tEntityMgr has no declaration of 0x00525081.
		if (((tObject_00525081 *)&g_008e1060)->fn_00525081() == id)
			g_0096908c->vfunction5("ESGWarning", 0, (long)g_007a6d94, 0.25f);
		return 0x20;
	}
	if (field_68 > 0.0f)
		return 0;
	if (vfunction140() == 5)
		return 0;
	if (!vfunction134())
		return 0;
	for (int i = 0, count = vfunction106(); i < count; i++)
	{
		if (field_480[i] < 1e-07f)
		{
			field_480[i] = 0.0f;
			field_4c8 = i;
			fn_004dcdde(i, param_1);
			result = 0;
			field_4c0 = 0;
			if (!param_2)
				break;
		}
	}
	field_4c0 = 1;
	return result;
}
