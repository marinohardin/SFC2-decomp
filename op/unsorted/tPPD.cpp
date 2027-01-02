#define tvectormath_destructor	// MATCH-ONLY: the global matrix registers an empty destructor at exit
#include "Tiger/tvectormath.h"
#include "unsorted/tPPD.h"
#include "unsorted/fn_0040ce21_type.h"

// HYPOTHESIS: a global matrix at 0x0092f1d0; its name is not known. Its empty destructor is the lone
// `ret` at 0x004bd431.
// FUNCTION: STARFLEETOP 0x004ea5b4
// FUNCTION: STARFLEETOP 0x004ea5c5
tMatrix g_0092f1d0;

// FUNCTION: STARFLEETOP 0x004ea5d7
unsigned tPPD::mStreamOutSystemSpecificData(tSFCStream &s, unsigned int aFlags, unsigned int mode)
{
	static fn_0040ce21_type marker("tPPD::mStreamOutSystemSpecificData");

	return tBaseWeapon::mStreamOutSystemSpecificData(s, aFlags, mode);
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004ea61b _$E7

// HYPOTHESIS: a byte table of seven entries, indexed by vfunction114's and vfunction116's first argument.
extern unsigned char g_00857508[];

#include "unsorted/tIndividualShipSystem.h"
#include "unsorted/tEntityMgr.h"

extern tEntityMgr g_008e1060;
extern const float g_00798378;
extern const float g_007a94ac;
extern const float g_00857510[];

int __cdecl fn_00453c60(const char* name, int a2, int a3);

// FUNCTION: STARFLEETOP 0x004ea61c
tPPD::tPPD(int param_1, fn_004e1e99_arg* param_2)
	: tBaseWeapon(param_1)
{
	static fn_0040ce21_type marker("Plasmatic Pulsar Monkeys");
	fWeaponType = param_2->field_00;
	field_100 = param_2->field_04;
	field_104 = param_2->field_08;
	field_108 = param_2->field_0c;
	vfunction65(0);
	vfunction124(0);
	field_18 = fn_00453c60("Disruptor", 39067, 0);
	vfunction148();
	field_110 = 16;
	for (int i = 0; i < 6; ++i)
	{
		field_471[i] = 0;
		field_478[i] = 0.0;
		flags.field_498[i] = 0;
		values.field_49c[i] = 0;
	}
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004ea711 _$E10

// FUNCTION: STARFLEETOP 0x004ea712
bool tPPD::fn_004ea712(tPhysicalEntity *aTarget)
{
	field_f4 = g_008e1060.mGetDistanceFromEntities((tEntity*)vfunction33(), (tEntity*)aTarget);
	if (field_fc == 1)
	{
		if (field_f4 < g_00798378 && field_f4 > g_007a94ac)
			return true;
	}
	else
	{
		if (field_f4 >= g_00857510[0] && field_f4 < g_00857510[6])
			return true;
	}
	return false;
}

// FUNCTION: STARFLEETOP 0x004ea775
int tPPD::vfunction133()
{
	field_f4 = g_008e1060.mGetDistanceFromEntities((tEntity*)vfunction33(), vfunction34());
	if (field_fc == 1)
	{
		if (field_f4 >= g_00798378)
			return 1;
		if (field_f4 > g_007a94ac)
			return 0;
	}
	else if (field_f4 >= g_00857510[0])
	{
		if (field_f4 >= g_00857510[6])
			return 1;
		return 0;
	}
	return -1;
}

// FUNCTION: STARFLEETOP 0x004ea7e3
float tPPD::vfunction74(float param_1, float param_2)
{
	float old0 = field_3c;
	float old1 = fSecondCharge;
	float old2 = fThirdCharge;
	float old3 = fFourthCharge;
	int count = vfunction106();

	field_3c = field_471[0] ? field_38 : field_3c;
	if (count > 1)
		fSecondCharge = field_471[1] ? field_38 : fSecondCharge;
	if (count > 2)
		fThirdCharge = field_471[2] ? field_38 : fThirdCharge;
	if (count > 3)
		fFourthCharge = field_471[3] ? field_38 : fFourthCharge;

	float result = tBaseWeapon::vfunction74(param_1, param_2);

	field_3c = field_471[0] ? old0 : field_3c;
	if (count > 1)
		fSecondCharge = field_471[1] ? old1 : fSecondCharge;
	if (count > 2)
		fThirdCharge = field_471[2] ? old2 : fThirdCharge;
	if (count > 3)
		fFourthCharge = field_471[3] ? old3 : fFourthCharge;
	fn_004eb095();
	return result;
}

// FUNCTION: STARFLEETOP 0x004ea91f
void tPPD::vfunction124(int param_1)
{
	float rest = (4 - param_1) * fMainWeaponPowerRequest;
	fHolding = param_1;
	if (field_fc == 0)
		vfunction71((float)(param_1 * 2));
	else if (field_fc == 1)
		vfunction71((float)(param_1 * 5));
	else
		vfunction71((float)param_1);
	field_34 = rest;
}

// FUNCTION: STARFLEETOP 0x004ea993
float tPPD::vfunction114(unsigned char param_1, int param_2, int param_3)
{
	if (param_1 >= 7)
		return 0.0f;
	return g_00857508[param_1];
}

// FUNCTION: STARFLEETOP 0x004ea9b9
float tPPD::vfunction116(unsigned char param_1)
{
	if (param_1 >= 7)
		return 0.0f;
	return g_00857508[param_1];
}

// FUNCTION: STARFLEETOP 0x004ea9df
float tPPD::vfunction118(unsigned char param_1)
{
	if (param_1 >= 7)
		return 0.0f;
	return g_00857508[param_1];
}

// HYPOTHESIS: the table handed to fn_004d6f22 with its entry count; its element type is not
// known.

// HYPOTHESIS: the member of the 0x148 object that 0x004d6fd4 is, declared as its unit
// defines it.
void __fastcall fn_004d6fd4(fn_004d77ec_type* table);

// HYPOTHESIS: declared as the symbol table has 0x0050bfaa. The original loads the 0x148 object
// into ecx for this call, so it is probably a member of that object.
void fn_0050bfaa(void);

// FUNCTION: STARFLEETOP 0x004eaa05
void tPPD::vfunction148()
{
	// MATCH-ONLY: the cast of the function; it passes the 0x148 object in ecx and keeps the
	// symbol table's name.
	((void (__fastcall*)(fn_004e2895_field148_type*))fn_0050bfaa)(&field_148);
	// MATCH-ONLY: the cast; 0x004d6fd4 is claimed as a __fastcall free function.
	fn_004d6fd4((fn_004d77ec_type*)&field_148);
	field_148.fn_004d6f22(g_00857510, 7);
}

extern const float g_007a94b0;
extern const float g_007a94b4;

// MATCH-ONLY: 0x004eab22 keeps modes 2, 1 and 0 in the original VC6 case layout.

// FUNCTION: STARFLEETOP 0x004eaa2a
int tPPD::vfunction136(char param_1)
{
	bool fired = false;
	int result;
	int count = 0;
	while ((result = fn_004d87e3(0)) == 0x200)
	{
		if (field_3c < field_38 || vfunction106() <= 0)
		{
			result = 8;
			break;
		}
		if (fTarget == -1)
		{
			result = 0x40;
			break;
		}
		if (!vfunction132(0))
		{
			result = 4;
			break;
		}
		if (!vfunction64())
		{
			result = 0x20;
			break;
		}
		int status = vfunction133();
		if (status != 0)
		{
			result = (status >= 0) + 1;
			break;
		}
		fn_004eafa6(fn_004d786e());
		fired = true;
		vfunction103();
		vfunction65(field_fc);
		vfunction147();
		++count;
		if (!param_1 || count >= 5)
			break;
	}
	if (fired)
		result = 0;
	return result;
}

// FUNCTION: STARFLEETOP 0x004eab22
void tPPD::vfunction65(char param_1)
{
	char oldMode = field_fc;
	float scale = 0.0f;
	field_fc = param_1;
	unsigned char mode = param_1;
	switch (mode)
	{
	case 2:
		if (oldMode == 0)
			scale = 0.5f;
		else if (oldMode == 1)
			scale = g_007a94b4;
		field_38 = 4.0f;
		fMainWeaponPowerRequest = 2.0f;
		break;
	case 1:
		if (oldMode == 0)
			scale = 1.5f;
		else if (oldMode == 2)
			scale = 3.0f;
		field_38 = 12.0f;
		fMainWeaponPowerRequest = 6.0f;
		break;
	case 0:
		if (oldMode == 1)
			scale = g_007a94b0;
		else if (oldMode == 2)
			scale = 2.0f;
		field_38 = 8.0f;
		fMainWeaponPowerRequest = 4.0f;
		break;
	}
	vfunction126(scale);
	vfunction124(fHolding);
}

// MATCH-ONLY: 0x004eabf6 keeps modes 2, 1 and 0 in the original VC6 case layout.
// FUNCTION: STARFLEETOP 0x004eabf6
float tPPD::vfunction142(char param_1, unsigned char param_2)
{
	if (param_1 != -1 && (param_1 >= fHolding || param_1 >= vfunction106()))
		return 0.0f;

	float result = 0.0f;
	switch (param_2)
	{
	case 2:
		result = 1.0f;
		break;
	case 1:
		result = 5.0f;
		break;
	case 0:
		result = 2.0f;
		break;
	}
	return result;
}

// MATCH-ONLY: 0x004eac4d keeps modes 2, 1 and 0 in the original VC6 case layout.
// FUNCTION: STARFLEETOP 0x004eac4d
float tPPD::vfunction143(char param_1, unsigned char param_2)
{
	if (param_1 != -1 && (param_1 < fHolding || param_1 >= vfunction106()))
		return 0.0f;

	float result = 0.0f;
	switch (param_2)
	{
	case 2:
		result = 2.0f;
		break;
	case 1:
		result = 6.0f;
		break;
	case 0:
		result = 4.0f;
		break;
	}
	return result;
}
