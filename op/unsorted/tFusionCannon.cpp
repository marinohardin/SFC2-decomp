#define tvectormath_destructor
#include "Tiger/tvectormath.h"
#include "unsorted/tFusionCannon.h"
#include "unsorted/fn_0040ce21_type.h"
#include "unsorted/tIndividualShipSystem.h"
#include "unsorted/fn_0090bed8_type.h"
#include "unsorted/tAICaptain.h"

// HYPOTHESIS: a global matrix at 0x0092ed08; its name is not known.
// FUNCTION: STARFLEETOP 0x004de2e0
// FUNCTION: STARFLEETOP 0x004de2f1
tMatrix g_0092ed08;

// FUNCTION: STARFLEETOP 0x004de303
unsigned tFusionCannon::mStreamOutSystemSpecificData(tSFCStream &s, unsigned int aFlags, unsigned int mode)
{
	static fn_0040ce21_type marker("tFusionCannon::mStreamOutSystemSpecificData");

	return tBaseWeapon::mStreamOutSystemSpecificData(s, aFlags, mode);
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004de347 _$E8

int __cdecl fn_00453c60(const char* name, int a2, int a3);

// FUNCTION: STARFLEETOP 0x004de348
tFusionCannon::tFusionCannon(int param_1, fn_004e1e99_arg* param_2)
	: tBaseWeapon(param_1)
{
	static fn_0040ce21_type marker("My hand is linked to the trigger!");
	fWeaponType = param_2->field_00;
	field_100 = param_2->field_04;
	field_104 = param_2->field_08;
	field_108 = param_2->field_0c;
	field_470[0] = 0.0f;
	field_470[1] = 0.0f;
	field_470[2] = 0.0f;
	field_470[3] = 0.0f;
	vfunction65(0);
	vfunction124(0);
	field_18 = fn_00453c60("Fusion", 26000, 0);
	vfunction148();
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004de41c _$E10

// FUNCTION: STARFLEETOP 0x004de41d
void tFusionCannon::vfunction124(int param_1)
{
	float rest = (4 - param_1) * fMainWeaponPowerRequest;
	fHolding = param_1;
	// Slot 71 takes a float (tBaseWeapon.h).
	// MATCH-ONLY: the (float) cast keeps the member's address in a register for both reads.


	vfunction71((float)(fMainWeaponPowerRequest * 0.5f) * param_1);
	field_34 = rest;
}

// Byte tables for the three modes, one row of six per range step.
extern unsigned char g_008564a4[][6];
extern unsigned char g_008564c8[][6];
extern unsigned char g_008564ec[][6];

// 1/6, as the other weapons' units declare it.
extern float g_0079bc20;

// FUNCTION: STARFLEETOP 0x004de467
float tFusionCannon::vfunction114(unsigned char param_1, int param_2, int param_3)
{
	// HYPOTHESIS: param_2 is unused, as in tPhaserBank's override.
	if (param_1 >= 6)
		return 0.0f;

	float sum = 0.0f;
	for (int i = 1; i <= 6; i++)
	{
		unsigned char row = (unsigned char)(i + param_3 - 1);
		unsigned char col = param_1;
		if (row >= 6)
		{
			col = (unsigned char)(row + param_1 - 5);
			row = 5;
		}
		switch ((unsigned char)field_fc)
		{
		case 0:
			sum += g_008564a4[row][col];
			break;
		case 1:
			sum += g_008564c8[row][col];
			break;
		case 7:
			sum += g_008564ec[row][col];
			break;
		}
	}
	return sum * g_0079bc20;
}

// The table for the other weapon types this class serves.
extern unsigned char g_00856510[][6];

// FUNCTION: STARFLEETOP 0x004de50c
float tFusionCannon::vfunction116(unsigned char param_1)
{
	if (fWeaponType == 0x13)
	{
		switch ((unsigned char)field_fc)
		{
		case 0:
			return g_008564a4[5][param_1];
		case 1:
			return g_008564c8[5][param_1];
		case 7:
			return g_008564ec[5][param_1];
		}
	}
	else if (param_1 < 3)
	{
		return g_00856510[5][param_1];
	}
	return 0.0f;
}

// FUNCTION: STARFLEETOP 0x004de588
float tFusionCannon::vfunction118(unsigned char param_1)
{
	if (fWeaponType == 0x13)
	{
		switch ((unsigned char)field_fc)
		{
		case 0:
			return g_008564a4[0][param_1];
		case 1:
			return g_008564c8[0][param_1];
		case 7:
			return g_008564ec[0][param_1];
		}
	}
	else if (param_1 < 3)
	{
		return g_00856510[0][param_1];
	}
	return 0.0f;
}

// HYPOTHESIS: the member of the 0x148 object that 0x004d6fd4 is, declared as its unit
// defines it.
void __fastcall fn_004d6fd4(fn_004d77ec_type* table);

// HYPOTHESIS: declared as the symbol table has 0x0050bfaa. The original loads the 0x148 object
// into ecx for it.
void fn_0050bfaa(void);

// HYPOTHESIS: the tables handed to fn_004d6f22 with their entry counts.
extern unsigned char g_00856534[];
extern unsigned char g_007a72c0[];
extern unsigned char g_007a72c4[];

// FUNCTION: STARFLEETOP 0x004de604
void tFusionCannon::vfunction148()
{
	// MATCH-ONLY: the cast; 0x0050bfaa is claimed as a free function.
	((void (__fastcall*)(fn_004e2895_field148_type*))fn_0050bfaa)(&field_148);
	// MATCH-ONLY: the cast; 0x004d6fd4 is claimed as a __fastcall free function.
	fn_004d6fd4((fn_004d77ec_type*)&field_148);

	if (fWeaponType == 0x13)
	{
		switch ((unsigned char)field_fc)
		{
		case 0:
			field_148.fn_004d6f22(g_00856534, 6);
			break;
		case 1:
			field_148.fn_004d6f22(g_00856534, 3);
			field_148.fn_004d6f22(g_007a72c0, 1);
			break;
		case 7:
			field_148.fn_004d6f22(g_00856534, 3);
			field_148.fn_004d6f22(g_007a72c4, 1);
			break;
		}
	}
	else
	{
		switch ((unsigned char)field_fc)
		{
		case 0:
		case 1:
		case 7:
			field_148.fn_004d6f22(g_00856534, 3);
			break;
		}
	}
}

// FUNCTION: STARFLEETOP 0x004de68a
int tFusionCannon::vfunction136(char param_1)
{
	bool fired = false;
	int result;
	int count = 0;
	while ((result = fn_004d87e3(0)) == 0x200)
	{
		if (!vfunction134())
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
		fn_004df0c2(fn_004d786e());
		if (vfunction144() > 0)
			vfunction145(vfunction144() - 1);
		if (fFourthCharge == field_38)
		{
			fFourthCharge = 0.0f;
			if (field_fc != 7)
				field_470[3] = 100.0f;
		}
		else if (fThirdCharge == field_38)
		{
			fThirdCharge = 0.0f;
			if (field_fc != 7)
				field_470[2] = 100.0f;
		}
		else if (fSecondCharge == field_38)
		{
			fSecondCharge = 0.0f;
			if (field_fc != 7)
				field_470[1] = 100.0f;
		}
		else
		{
			field_3c = 0.0f;
			if (field_fc != 7)
				field_470[0] = 100.0f;
		}
		fired = true;
		vfunction65(field_fc);
		++count;
		if (!param_1 || count >= 5)
			break;
	}
	if (fired)
		result = 0;
	return result;
}

// FUNCTION: STARFLEETOP 0x004de833
void tFusionCannon::vfunction65(char param_1)
{
	char previous = field_fc;
	float ratio = 0.0f;
	field_fc = param_1;
	switch ((unsigned char)param_1)
	{
	case 0:
		if (previous == 1)
			ratio = 0.5f;
		else if (previous == 7)
			ratio = 2.0f / 7.0f;
		fMainWeaponPowerRequest = field_38 = 2.0f;
		break;
	case 1:
		if (previous == 0)
			ratio = 2.0f;
		else if (previous == 7)
			ratio = 4.0f / 7.0f;
		fMainWeaponPowerRequest = field_38 = 4.0f;
		break;
	case 7:
		if (previous == 0)
			ratio = 3.5f;
		else if (previous == 1)
			ratio = 1.75f;
		fMainWeaponPowerRequest = field_38 = 7.0f;
		break;
	}
	vfunction126(ratio);
	vfunction124(fHolding);
}

// FUNCTION: STARFLEETOP 0x004de8ed
float tFusionCannon::vfunction142(char param_1, unsigned char param_2)
{
	if (param_1 != -1 && (param_1 >= fHolding || param_1 >= vfunction106()))
		return 0.0f;

	float result = 0.0f;
	switch (param_2)
	{
	case 0:
		result = 1.0f;
		break;
	case 1:
		result = 2.0f;
		break;
	case 7:
		result = 3.5f;
		break;
	}
	return result;
}

// FUNCTION: STARFLEETOP 0x004de946
float tFusionCannon::vfunction143(char param_1, unsigned char param_2)
{
	if (param_1 != -1 && (param_1 >= fHolding || param_1 >= vfunction106()))
		return 0.0f;

	float result = 0.0f;
	switch (param_2)
	{
	case 0:
		result = 2.0f;
		break;
	case 1:
		result = 4.0f;
		break;
	case 7:
		result = 7.0f;
		break;
	}
	return result;
}

extern char g_0090b750;

// FUNCTION: STARFLEETOP 0x004de9a3
float tFusionCannon::vfunction74(float param_1, float param_2)
{
	if (field_45)
	{
		// HYPOTHESIS: 0x00518603 is tAIECMOfficer's slot, called directly with ecx = 0x0090bed8,
		// the global taken as the officer's tExtraEnergyRequest part.
		float avail = ((tAIECMOfficer *)((char *)&g_0090bed8 - 0x14))->tAIECMOfficer::vfunction3_for_tExtraEnergyRequest() * param_1 * param_2;
		if (vfunction106() > 0)
		{
			field_d8 = ((tAIECMOfficer *)((char *)&g_0090bed8 - 0x14))->tAIECMOfficer::vfunction3_for_tExtraEnergyRequest() * param_2 * fMainWeaponPowerRequest;
			float thresh = g_0090b750 ? field_d8 : 0.0f;
			int banks = vfunction106();
			float m;
			if (avail > field_d8)
				m = field_d8;
			else
				m = avail;
			if (field_3c < field_38 && avail >= thresh && field_470[0] <= 0.0f)
			{
				float *p = &field_3c;
				*p = m + *p;
				avail = avail - m;
				param_1 = param_1 - fMainWeaponPowerRequest;
				fn_004d82e3(&param_1);
				fn_004d82cd(p);
			}
			else if (field_3c < field_38 && avail < thresh && field_3c != 0.0f)
			{
				field_3c -= field_d8 * 0.5f;
			}
			if (banks > 1 && avail >= thresh && fSecondCharge < field_38 && field_470[1] <= 0.0f)
			{
				if (avail > field_d8)
					m = field_d8;
				else
					m = avail;
				float *p = &fSecondCharge;
				*p = m + *p;
				avail = avail - m;
				param_1 = param_1 - fMainWeaponPowerRequest;
				fn_004d82e3(&param_1);
				fn_004d82cd(p);
			}
			else if (fSecondCharge < field_38 && banks > 1 && avail < thresh && fSecondCharge != 0.0f)
			{
				fSecondCharge -= field_d8 * 0.5f;
			}
			if (banks > 2 && avail >= thresh && fThirdCharge < field_38 && field_470[2] <= 0.0f)
			{
				if (avail > field_d8)
					m = field_d8;
				else
					m = avail;
				float *p = &fThirdCharge;
				*p = m + *p;
				avail = avail - m;
				param_1 = param_1 - fMainWeaponPowerRequest;
				fn_004d82e3(&param_1);
				fn_004d82cd(p);
			}
			else if (fThirdCharge < field_38 && banks > 2 && avail < thresh && fThirdCharge != 0.0f)
			{
				fThirdCharge -= field_d8 * 0.5f;
			}
			if (banks > 3 && avail >= thresh && fFourthCharge < field_38 && field_470[3] <= 0.0f)
			{
				if (avail > field_d8)
					m = field_d8;
				else
					m = avail;
				float *p = &fFourthCharge;
				*p = m + *p;
				avail = avail - m;
				param_1 = param_1 - fMainWeaponPowerRequest;
				fn_004d82e3(&param_1);
				fn_004d82cd(p);
			}
			else if (fFourthCharge < field_38 && banks > 3 && avail < thresh && fFourthCharge != 0.0f)
			{
				fFourthCharge -= field_d8 * 0.5f;
			}
			if (banks < 4)
				fFourthCharge = 0.0f;
			if (banks < 3)
				fThirdCharge = 0.0f;
			if (banks < 2)
				fSecondCharge = 0.0f;
			if (banks < 1)
				field_3c = 0.0f;
			if (fFourthCharge == field_38)
			{
				if ((char)fHolding != 4)
					vfunction124(4);
			}
			else if (fThirdCharge == field_38)
			{
				if ((char)fHolding != 3)
					vfunction124(3);
			}
			else if (fSecondCharge == field_38)
			{
				if ((char)fHolding != 2)
					vfunction124(2);
			}
			else if (field_3c == field_38)
			{
				if ((char)fHolding != 1)
					vfunction124(1);
			}
			else
			{
				if ((char)fHolding != 0)
				{
					vfunction124(0);
					// MATCH-ONLY: the return places the call the five branches share here, as in
					// tBaseWeapon's slot 74.
					return param_1;
				}
			}
		}
		else
		{
			field_d8 = 0.0f;
		}
	}
	return param_1;
}

// FUNCTION: STARFLEETOP 0x004ded9e
float tFusionCannon::fn_004ded9e(float param_1, float param_2)
{
	if (vfunction144() == 0)
	{
		field_3c = 0.0f;
		return param_1;
	}
	float result = tFusionCannon::vfunction74(param_1, param_2);
	vfunction106();
	if (field_470[0] > 0.0f)
	{
		vfunction103();
		field_470[0] -= param_2 * 100.0f;
		if (field_470[0] < 0.0f)
			field_470[0] = 0.0f;
		fn_004d82e3(&field_470[0]);
	}
	if (field_470[1] > 0.0f)
	{
		fSecondCharge = 0.0f;
		field_470[1] -= param_2 * 100.0f;
		fn_004d82e3(&field_470[1]);
	}
	if (field_470[2] > 0.0f)
	{
		fThirdCharge = 0.0f;
		field_470[2] -= param_2 * 100.0f;
		fn_004d82e3(&field_470[2]);
	}
	if (field_470[3] > 0.0f)
	{
		fFourthCharge = 0.0f;
		field_470[3] -= param_2 * 100.0f;
		fn_004d82e3(&field_470[3]);
	}
	return result;
}

// FUNCTION: STARFLEETOP 0x004deeca
void tFusionCannon::vfunction103()
{
	field_3c = 0.0f;
	field_46 = 1;
}

// FUNCTION: STARFLEETOP 0x004deed4
float tFusionCannon::vfunction135(unsigned char param_1)
{
	float base = tBaseWeapon::vfunction135(param_1);
	float result = 0.0f;
	if (param_1 == 0)
		result = field_470[0] * 0.01f;
	else if (param_1 == 1)
		result = field_470[1] * 0.01f;
	else if (param_1 == 2)
		result = field_470[2] * 0.01f;
	else if (param_1 == 3)
		result = field_470[3] * 0.01f;
	if (base > result)
		result = base;
	return result;
}
