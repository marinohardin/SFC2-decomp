//	fn_00524933.h: the object at +0x20 of tAIShieldReinforcementOfficer.

#ifndef fn_00524933_h
#define fn_00524933_h 1

#include "unsorted/tObject_00528a11.h"

struct fn_00524933_Entry;

// HYPOTHESIS: 0x48 bytes; a copy of the entry pointers, and a selector at +0xc.
class fn_00524933
{
public:
	fn_00524933(fn_00524933_Entry **entries, int count);
	long fn_005249e6(int aShipID, int *param, float *range);
	long fn_00524a9c(float *range);

	fn_00524933_Entry **field_0x0;
	unsigned char field_0x4;
	int field_0x8;
	tObject_00528a11 field_0xc;
	// HYPOTHESIS: the entry the direction is in now and the time it entered it.
	int field_0x30;
	float field_0x34;
	// HYPOTHESIS: the entry it goes to next (-1 for none) and the time it does.
	short field_0x38;
	float field_0x3c;
	// HYPOTHESIS: which way it goes through the entries: 1 down, 2 up, 0 not known.
	int field_0x40;
	// HYPOTHESIS: the time the direction jumps to the opposite one, 1000 for never.
	float field_0x44;
};

#endif	// fn_00524933_h
