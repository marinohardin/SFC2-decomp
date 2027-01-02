//	tPhotonTube.cpp: tPhotonTube, a photon tube.
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#define tvectormath_destructor
#include "Tiger/tvectormath.h"
#include "unsorted/tPhotonTube.h"
#include "unsorted/fn_0040ce21_type.h"
#include "unsorted/tHeavyPhotonTube.h"
#include "unsorted/tEntityMgr.h"

// HYPOTHESIS: a global tMatrix at 0x0092f078; its name is not known.
// FUNCTION: STARFLEETOP 0x004e6582
// FUNCTION: STARFLEETOP 0x004e6593
tMatrix g_0092f078;

// FUNCTION: STARFLEETOP 0x004e65a5
unsigned tPhotonTube::mStreamOutSystemSpecificData(tSFCStream &s, unsigned int aFlags, unsigned int mode)
{
	static fn_0040ce21_type marker("tPhotonTube::mStreamOutSystemSpecificData");

	return tBaseWeapon::mStreamOutSystemSpecificData(s, aFlags, mode);
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004e65e9 _$E8

// HYPOTHESIS: a float constant; name not known.
extern float g_007a8a28;

int __cdecl fn_00453c60(const char* name, int a2, int a3);

// FUNCTION: STARFLEETOP 0x004e65ea
tPhotonTube::tPhotonTube(int param_1, fn_004e1e99_arg* param_2)
	: tBaseWeapon(param_1)
{
	static fn_0040ce21_type marker("My Cannons to the right of me!");
	fWeaponType = param_2->field_00;
	field_100 = param_2->field_04;
	field_104 = param_2->field_08;
	field_108 = param_2->field_0c;
	vfunction65(0);
	field_18 = fn_00453c60("PhotonTube", 46270, 0);
	// MATCH-ONLY: the original calls the body at 0x004e0094, claimed as tHeavyPhotonTube's.
	((tHeavyPhotonTube*)this)->tHeavyPhotonTube::vfunction124(0);
	vfunction148();
	field_470 = (unsigned char)field_148.fn_004d7099(g_007a8a28);
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004e66b9 _$E10

extern tEntityMgr g_008e1060;
// The first of the seven range bounds, which are floats in a row.
extern const float g_00857108;

// MATCH-ONLY: 0x004e66ba returns from every arm; with a shared return 0 at the end VC6 keeps the
// last copy of the return 1 instead of the first.
// FUNCTION: STARFLEETOP 0x004e66ba
int tPhotonTube::vfunction133()
{
	field_f4 = g_008e1060.mGetDistanceFromEntities((tEntity*)vfunction33(), vfunction34());
	if (field_fc == 1)
	{
		if (field_f4 >= (&g_00857108)[3])
			return 1;
		else
			return 0;
	}
	else if (field_fc == 3)
	{
		if (field_f4 < (&g_00857108)[3])
			return -1;
		else if (field_f4 > (&g_00857108)[6])
			return 1;
		else
			return 0;
	}
	else
	{
		if (field_f4 < g_00857108)
			return 0;
		else if (field_f4 > (&g_00857108)[5])
			return 1;
		else if (fWeaponType == 16)
		{
			if (field_f4 >= (&g_00857108)[2])
				return 1;
			else
				return 0;
		}
		else
			return 0;
	}
}

extern unsigned char g_00857058[];
extern unsigned char g_00857084[];
extern unsigned char g_008570b0[];
extern unsigned char g_008570dc[];

extern float g_0079bc20;

// MATCH-ONLY: 0x004e6751 spells the type-16 mode-1 advance separately for VC6's case layout.
// FUNCTION: STARFLEETOP 0x004e6751
float tPhotonTube::vfunction114(unsigned char param_1, int param_2, int param_3)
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
			unsigned char mode;
			switch (type)
			{
			case 16:
				if (param_1 >= 3)
					goto L_next;
				mode = field_fc;
				switch (mode)
				{
				case 0:
					sum += g_00857084[offset + param_1];
					break;
				case 1:
					offset += 7;
					continue;
				}
				break;
			case 15:
				mode = field_fc;
				switch (mode)
				{
				case 3:
					sum += g_008570b0[offset + param_1];
					break;
				case 1:
					sum += g_008570dc[offset + param_1];
					break;
				case 0:
					sum += g_00857058[offset + param_1];
					break;
				}
				break;
			}
		L_next:
			offset += 7;
		} while (offset < 42);
	}
	return sum * g_0079bc20;
}

// MATCH-ONLY: 0x004e6813 keeps separate zero-return arms for VC6's type-16 dispatch.
// FUNCTION: STARFLEETOP 0x004e6813
float tPhotonTube::vfunction116(unsigned char param_1)
{
	unsigned char mode;
	switch (fWeaponType)
	{
	case 16:
		if (param_1 >= 3)
			goto L_zero;
		mode = field_fc;
		switch (mode)
		{
		case 0:
			return g_00857084[param_1];
		case 1:
			return 0.0f;
		case 3:
			return 0.0f;
		}
		goto L_zero;
	case 15:
		mode = field_fc;
		switch (mode)
		{
		default:
		L_zero:
			return 0.0f;
		case 3:
			return g_008570b0[35 + param_1];
		case 1:
			return g_008570dc[35 + param_1];
		case 0:
			return g_00857058[35 + param_1];
		}
	default:
		goto L_zero;
	}
}

// MATCH-ONLY: 0x004e68a6 keeps separate zero-return arms for VC6's type-16 dispatch.
// FUNCTION: STARFLEETOP 0x004e68a6
float tPhotonTube::vfunction118(unsigned char param_1)
{
	unsigned char mode;
	switch (fWeaponType)
	{
	case 16:
		if (param_1 >= 3)
			goto L_zero;
		mode = field_fc;
		switch (mode)
		{
		case 0:
			return g_00857084[param_1];
		case 1:
			return 0.0f;
		case 3:
			return 0.0f;
		}
		goto L_zero;
	case 15:
		mode = field_fc;
		switch (mode)
		{
		default:
		L_zero:
			return 0.0f;
		case 3:
			return g_008570b0[param_1];
		case 1:
			return g_008570dc[param_1];
		case 0:
			return g_00857058[param_1];
		}
	default:
		goto L_zero;
	}
}

extern const float g_007a8a2c;
extern const float g_007a8a30;

// FUNCTION: STARFLEETOP 0x004e6939
void tPhotonTube::vfunction148()
{
	field_148.fn_0050bfaa();
	field_148.fn_004d6fd4();
	if (fWeaponType == 15)
	{
		unsigned char mode = field_fc;
		switch (mode)
		{
		case 0:
			field_148.fn_004d6f22(&g_00857108, 7);
			break;
		case 1:
			field_148.fn_004d6f22(&g_00857108, 7);
			break;
		case 3:
			field_148.fn_004d6f22(&g_00857108, 7);
			break;
		}
	}
	else if (fWeaponType == 16)
	{
		unsigned char mode = field_fc;
		switch (mode)
		{
		case 0:
			field_148.fn_004d6f22(&g_00857108, 3);
			break;
		case 1:
			field_148.fn_004d6f22(&g_00857108, 0);
			break;
		case 3:
			field_148.fn_004d6f22(&g_00857108, 0);
			break;
		}
	}
}

// FUNCTION: STARFLEETOP 0x004e69a0
float tPhotonTube::vfunction119()
{
	return g_007a8a28;
}

// FUNCTION: STARFLEETOP 0x004e69a7
float tPhotonTube::vfunction120(unsigned char param_1)
{
	if (param_1 <= field_470 && fWeaponType != 0x10)
	{
		// HYPOTHESIS: the mode byte is read unsigned here; tBaseWeapon declares it as a char.
		switch ((unsigned char)field_fc)
		{
		case 0:
			return g_007a8a2c;
		case 1:
			return g_007a8a30;
		}
	}
	return 0.0f;
}

// MATCH-ONLY: 0x004e6aff spells the mode-3 branch polarity to preserve VC6's jump layout.

// FUNCTION: STARFLEETOP 0x004e69e4
int tPhotonTube::vfunction136(char param_1)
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
		fn_004e6dc6(value);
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

// FUNCTION: STARFLEETOP 0x004e6aff
void tPhotonTube::vfunction65(char param_1)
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
		field_38 = 8.0f;
		fMainWeaponPowerRequest = 4.0f;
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
		field_38 = 4.0f;
		fMainWeaponPowerRequest = 2.0f;
		break;
	}
	vfunction126(scale);
	vfunction124(fHolding);
}

// MATCH-ONLY: 0x004e6b9f keeps separate 0 and 3 arms for VC6 to fold into the shared return.
// FUNCTION: STARFLEETOP 0x004e6b9f
float tPhotonTube::vfunction142(char param_1, unsigned char param_2)
{
	if (param_1 != -1 && (param_1 >= fHolding || param_1 >= vfunction106()))
		return 0.0f;

	float result = 0.0f;
	switch (param_2)
	{
	case 0:
		result = 1.0f;
		goto L_return;
	case 3:
		result = 1.0f;
	default:
	L_return:
		return result;
	case 1:
		result = 2.0f;
		goto L_return;
	}
}

// MATCH-ONLY: 0x004e6bed keeps separate 0 and 3 arms for VC6 to fold into the shared return.
// FUNCTION: STARFLEETOP 0x004e6bed
float tPhotonTube::vfunction143(char param_1, unsigned char param_2)
{
	if (param_1 != -1 && (param_1 < fHolding || param_1 >= vfunction106()))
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
