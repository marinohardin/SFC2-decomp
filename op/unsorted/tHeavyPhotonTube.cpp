// Unit:      unsorted/tHeavyPhotonTube.cpp
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#define tvectormath_destructor
#include "Tiger/tvectormath.h"
#include "unsorted/tHeavyPhotonTube.h"
#include "unsorted/fn_0040ce21_type.h"
#include "unsorted/tIndividualShipSystem.h"
#include "unsorted/tEntityMgr.h"

extern tEntityMgr g_008e1060;

// Float constants at fixed exe addresses.
extern float g_007a77d8;
extern float g_007a77dc;
extern const float g_008567c8;
extern const float g_008567d4;
extern const float g_008567dc;
extern const float g_008567e0;

// HYPOTHESIS: a global matrix at 0x0092edb8; its name is not known.
// FUNCTION: STARFLEETOP 0x004dff5c
// FUNCTION: STARFLEETOP 0x004dff6d
tMatrix g_0092edb8;

// FUNCTION: STARFLEETOP 0x004dff7f
unsigned tHeavyPhotonTube::mStreamOutSystemSpecificData(tSFCStream &s, unsigned int aFlags, unsigned int mode)
{
	static fn_0040ce21_type marker("tHeavyPhotonTube::mStreamOutSystemSpecificData");

	return tBaseWeapon::mStreamOutSystemSpecificData(s, aFlags, mode);
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004dffc3 _$E8

int __cdecl fn_00453c60(const char* name, int a2, int a3);

// FUNCTION: STARFLEETOP 0x004dffc4
tHeavyPhotonTube::tHeavyPhotonTube(int param_1, fn_004e1e99_arg* param_2)
	: tBaseWeapon(param_1)
{
	static fn_0040ce21_type marker("My Cannons to the right of me!");
	fWeaponType = param_2->field_00;
	field_100 = param_2->field_04;
	field_104 = param_2->field_08;
	field_108 = param_2->field_0c;
	vfunction65(0);
	field_18 = fn_00453c60("PhotonTube", 46270, 0);
	vfunction124(0);
	vfunction148();
	field_470 = (unsigned char)field_148.fn_004d7099(g_007a77d8);
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004e0093 _$E10

// FUNCTION: STARFLEETOP 0x004e0094
void tHeavyPhotonTube::vfunction124(int param_1)
{
	float rest = (4 - param_1) * fMainWeaponPowerRequest;
	fHolding = param_1;
	// Slot 71 takes a float, as tBaseWeapon declares it (tIndividualShipSystem's 0x00436759).
	// MATCH-ONLY: the (float) cast keeps the member's address in a register for both reads.


	vfunction71((float)(fMainWeaponPowerRequest * 0.5f) * param_1);
	field_34 = rest;
}

// FUNCTION: STARFLEETOP 0x004e00de
int tHeavyPhotonTube::vfunction133()
{
	field_f4 = g_008e1060.mGetDistanceFromEntities((tEntity*)vfunction33(), vfunction34());
	if (field_fc == 1)
	{
		if (field_f4 >= g_008567d4)
			return 1;
	}
	else if (field_fc == 3)
	{
		if (field_f4 < g_008567d4)
			return -1;
		else if (field_f4 > g_008567e0)
			return 1;
	}
	else
	{
		if (field_f4 < g_008567c8)
			return 0;
		else if (field_f4 > g_008567dc)
			return 1;
	}
	return 0;
}

// Byte-table starting addresses used by the three modes.
extern unsigned char g_00856744[];
extern unsigned char g_00856770[];
extern unsigned char g_0085679c[];

extern float g_0079bc20;

// FUNCTION: STARFLEETOP 0x004e015b
float tHeavyPhotonTube::vfunction114(unsigned char param_1, int param_2, int param_3)
{
	if (param_1 >= 7)
		return 0.0f;

	float sum = 0.0f;
	if (param_3 < 6)
	{
		int type = fWeaponType;
		int offset = param_3 * 7;
		do
		{
			if (type == 17)
			{
				unsigned char mode = field_fc;
				switch (mode)
				{
				case 3:
					sum += g_00856770[offset + param_1];
					break;
				case 1:
					sum += g_0085679c[offset + param_1];
					break;
				case 0:
					sum += g_00856744[offset + param_1];
					break;
				}
			}
			offset += 7;
		} while (offset < 42);
	}
	return sum * g_0079bc20;
}

// MATCH-ONLY: 0x004e0248 shares the leading zero return to preserve VC6's case order.

// FUNCTION: STARFLEETOP 0x004e01e6
float tHeavyPhotonTube::vfunction116(unsigned char param_1)
{
	unsigned char mode;
	if (fWeaponType != 17)
		goto L_zero;
	mode = field_fc;
	switch (mode)
	{
	default:
	L_zero:
		return 0.0f;
	case 3:
		return g_00856770[35 + param_1];
	case 1:
		return g_0085679c[35 + param_1];
	case 0:
		return g_00856744[35 + param_1];
	}
}

// FUNCTION: STARFLEETOP 0x004e0248
float tHeavyPhotonTube::vfunction118(unsigned char param_1)
{
	unsigned char mode;
	if (fWeaponType != 17)
		goto L_zero;
	mode = field_fc;
	switch (mode)
	{
	default:
	L_zero:
		return 0.0f;
	case 3:
		return g_00856770[param_1];
	case 1:
		return g_0085679c[param_1];
	case 0:
		return g_00856744[param_1];
	}
}

// FUNCTION: STARFLEETOP 0x004e02aa
void tHeavyPhotonTube::vfunction148()
{
	field_148.fn_0050bfaa();
	field_148.fn_004d6fd4();
	if (fWeaponType == 17)
	{
		unsigned char mode = field_fc;
		switch (mode)
		{
		case 0:
			field_148.fn_004d6f22(&g_008567c8, 7);
			break;
		case 1:
			field_148.fn_004d6f22(&g_008567c8, 7);
			break;
		case 3:
			field_148.fn_004d6f22(&g_008567c8, 7);
			break;
		}
	}
}

// FUNCTION: STARFLEETOP 0x004e02ef
float tHeavyPhotonTube::vfunction119()
{
	return g_007a77d8;
}

// FUNCTION: STARFLEETOP 0x004e02f6
float tHeavyPhotonTube::vfunction120(unsigned char param_1)
{
	if (param_1 <= field_470)
	{
		// HYPOTHESIS: the byte at tBaseWeapon offset 0x30, field_30.
		if (field_30 == 1)
			return g_007a77dc;
		return g_007a77dc * 0.5f;
	}
	return 0.0f;
}

// MATCH-ONLY: 0x004e0442 spells the mode-3 branch polarity to preserve VC6's jump layout.

// FUNCTION: STARFLEETOP 0x004e0327
int tHeavyPhotonTube::vfunction136(char param_1)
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
		if (fTarget == -1 || vfunction140() == 5)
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
		float value = fn_004d786e();
		vfunction103();
		fn_004e06cc(value);
		fired = true;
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

// FUNCTION: STARFLEETOP 0x004e0442
void tHeavyPhotonTube::vfunction65(char param_1)
{
	char oldMode = field_fc;
	float scale = 0.0f;
	field_fc = param_1;
	unsigned char mode = param_1;
	switch (mode)
	{
	case 3:
		if (oldMode == 0)
			goto L_one;
		if (oldMode != 1)
			goto L_normal;
		goto L_half;
	case 1:
		if (oldMode == 0 || oldMode == 3)
			scale = 2.0f;
		field_38 = 16.0f;
		fMainWeaponPowerRequest = 8.0f;
		break;
	case 0:
		if (oldMode == 1)
		{
		L_half:
			scale = 0.5f;
		}
		else if (oldMode == 3)
		{
		L_one:
			scale = 1.0f;
		}
	L_normal:
		field_38 = 8.0f;
		fMainWeaponPowerRequest = 4.0f;
		break;
	}
	vfunction126(scale);
	vfunction124(fHolding);
}

// MATCH-ONLY: 0x004e04e2 keeps separate 0 and 3 arms for VC6 to fold into the shared return.
// FUNCTION: STARFLEETOP 0x004e04e2
float tHeavyPhotonTube::vfunction142(char param_1, unsigned char param_2)
{
	if (param_1 != -1 && (param_1 >= fHolding || param_1 >= vfunction106()))
		return 0.0f;

	float result = 0.0f;
	switch (param_2)
	{
	case 0:
		result = 2.0f;
		goto L_return;
	case 3:
		result = 2.0f;
	default:
	L_return:
		return result;
	case 1:
		result = 4.0f;
		goto L_return;
	}
}

// MATCH-ONLY: 0x004e0534 keeps separate 0 and 3 arms for VC6 to fold into the shared return.
// FUNCTION: STARFLEETOP 0x004e0534
float tHeavyPhotonTube::vfunction143(char param_1, unsigned char param_2)
{
	if (param_1 != -1 && (param_1 < fHolding || param_1 >= vfunction106()))
		return 0.0f;

	float result = 0.0f;
	switch (param_2)
	{
	case 0:
		result = 4.0f;
		goto L_return;
	case 3:
		result = 4.0f;
	default:
	L_return:
		return result;
	case 1:
		result = 8.0f;
		goto L_return;
	}
}
