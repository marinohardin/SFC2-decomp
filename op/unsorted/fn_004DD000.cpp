#include "unsorted/tWeaponMgr__tWeaponCreator.h"
#include "unsorted/tESG2.h"
#include "unsorted/tShipSystems.h"

// FUNCTION: STARFLEETOP 0x004dd1e5
bool tESG2::vfunction134()
{
	bool result = false;
	int i = 0;
	if (field_4c0 == 0 && vfunction106() > 0
		&& ((tShipSystems *)field_2c)->vfunction132() >= 0.0f
		&& vfunction64())
	{
		char count = vfunction106();
		for (; i < count; i++)
		{
			if (field_480[i] < 1e-06)
			{
				result = true;
				break;
			}
		}
	}
	return result;
}

// HYPOTHESIS: puts the first two entries in order of field_480, lowest first.
// FUNCTION: STARFLEETOP 0x004dd269
void tESG2::fn_004dd269()
{
	if (vfunction106() > 1 && field_480[0] > field_480[1])
	{
		fn_004d871f(&field_480[0], &field_480[1]);
		fn_004d871f(&field_490[0], &field_490[1]);
		fn_004d871f(&field_4d0[0], &field_4d0[1]);
		fn_004d8732(&field_4b0[0], &field_4b0[1]);
		fn_004d8732(&field_4a0[0], &field_4a0[1]);
		fn_004d8732(&field_470[0], &field_470[1]);
	}
}

// HYPOTHESIS: a float constant (1.0) kept at its own address next to tESG2's vftable, not a pooled literal.
extern const float g_007a6da4;

// FUNCTION: STARFLEETOP 0x004dd30d
int tESG2::vfunction156()
{
	int total = 0;
	int count = vfunction106();
	for (int i = 0; i < count; i++)
	{
		if (field_490[i] > 0.0f && field_490[i] <= g_007a6da4)
			total += field_4a0[i];
	}
	return total;
}

// FUNCTION: STARFLEETOP 0x004dd352
int tESG2::vfunction157(int param_1, int param_2, int* param_3)
{
	int count = vfunction106();
	for (int i = 0; i < count; i++)
	{
		if (field_470[i] != -1 && field_4b0[i] == param_2)
		{
			if (param_1 <= field_4a0[i])
			{
				if (param_3)
					*param_3 += param_1;
				field_4a0[i] -= param_1;
				return 0;
			}
			if (param_3)
				*param_3 += field_4a0[i];
			param_1 -= field_4a0[i];
			field_4a0[i] = 0;
		}
	}
	return param_1;
}

// FUNCTION: STARFLEETOP 0x004dd3cb
void tESG2::fn_004dd3cb(int aIndex)
{
	if (field_4a0[aIndex] > 0 && field_490[aIndex] <= g_007a6da4)
		field_4a0[aIndex] -= fn_004dda82(field_4a0[aIndex], field_4f4[field_4b0[aIndex]]);
}

// FUNCTION: STARFLEETOP 0x004dd414
int tESG2::fn_004dd414()
{
	int count = 0;
	for (int i = 0; i < 4; i++)
	{
		if (field_480[i] > 1e-07f)
			count++;
	}
	return count;
}

// HYPOTHESIS: the float argument is unused; the body only runs 0x004dd3cb on each of the four entries.
// FUNCTION: STARFLEETOP 0x004dd438
void tESG2::fn_004dd438(float param_1)
{
	for (int i = 0; i < 4; i++)
		fn_004dd3cb(i);
}

// HYPOTHESIS: a float constant (0.125) at its own address, as g_007a6da4.
extern const float g_007a6da8;

// FUNCTION: STARFLEETOP 0x004dda6f
float fn_004dda6f(int aValue)
{
	// HYPOTHESIS: the test of the argument is kept although both branches return the same constant.
	if (aValue)
		return g_007a6da8;
	return g_007a6da8;
}

// FUNCTION: STARFLEETOP 0x004dda7b
float fn_004dda7b()
{
	return g_007a6da4;
}

// FUNCTION: STARFLEETOP 0x004ddcb9
// FUNCTION: STARFLEETOP 0x004ddcaf
tESG_Creator g_ESG_Creator;
