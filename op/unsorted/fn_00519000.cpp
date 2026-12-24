// Unit:      unsorted/fn_00519000.cpp
// Functions: 0x00519895 to 0x00519c02, 9 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tAIOffensiveOfficer.h"
#include "unsorted/tAIWeaponOfficer.h"

// HYPOTHESIS: the officers at 0xfc seen through slots 7 to 9 (offsets 0x18 to 0x20), which
// return the short counts of tAIWeaponOfficer's 0x00513fd8, 0x00514108 and 0x005140c6;
// tAIOfficer.h declares the three slots void.
class c_00519a88_Officer
{
public:
	virtual void vfunction1();
	virtual void vfunction2();
	virtual void vfunction3();
	virtual void vfunction4();
	virtual void vfunction5();
	virtual void vfunction6();
	virtual short vfunction7();
	virtual short vfunction8();
	virtual short vfunction9();
};

// FUNCTION: STARFLEETOP 0x00519a88
short tAIOffensiveOfficer::fn_00519a88()
{
	int total = 0;
	for (int i = 0; i < field_0xf8; i++)
		total += ((c_00519a88_Officer *)field_0xfc[i])->vfunction7();
	return total;
}

// FUNCTION: STARFLEETOP 0x00519ac3
short tAIOffensiveOfficer::fn_00519ac3(float param_1)
{
	int total = 0;
	for (int i = 0; i < field_0xf8; i++)
		total += ((tAIWeaponOfficer *)field_0xfc[i])->fn_00514011(param_1);
	return total;
}

// FUNCTION: STARFLEETOP 0x00519b08
short tAIOffensiveOfficer::fn_00519b08()
{
	int total = 0;
	for (int i = 0; i < field_0xf8; i++)
		total += ((c_00519a88_Officer *)field_0xfc[i])->vfunction8();
	return total;
}

// FUNCTION: STARFLEETOP 0x00519b43
short tAIOffensiveOfficer::fn_00519b43(float param_1)
{
	int total = 0;
	for (int i = 0; i < field_0xf8; i++)
		total += ((tAIWeaponOfficer *)field_0xfc[i])->fn_00514067(param_1);
	return total;
}

// FUNCTION: STARFLEETOP 0x00519b88
short tAIOffensiveOfficer::fn_00519b88()
{
	int total = 0;
	for (int i = 0; i < field_0xf8; i++)
		total += ((c_00519a88_Officer *)field_0xfc[i])->vfunction9();
	return total;
}
