// Unit:      unsorted/fn_006CB000.cpp
// Functions: 0x006cb080 to 0x006cbea0, 23 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <stdio.h>
#include "unsorted/fn_006cc070_owner.h"

void fn_006bf550(int);
void fn_006cbb10(int *);

// HYPOTHESIS: the argument is an unknown record holding hexadecimal text at +0xf4.
// FUNCTION: STARFLEETOP 0x006cb2f0
int fn_006cb2f0(char *record)
{
	int value;
	if (sscanf(record + 0xf4, "%x", &value) != 1)
		return -1;
	return value;
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
int fn_006cb590(int, int, int, int);

// FUNCTION: STARFLEETOP 0x006cb570
int fn_006cb570(int a1, int a2)
{
	return fn_006cb590(a1, a2, 0, 5);
}

// FUNCTION: STARFLEETOP 0x006cb8e0
void fn_006cb8e0(fn_006cc070_owner *owner, int param_1)
{
	owner->field_00 = param_1;
	owner->field_78(owner, 1, owner->field_7c, 0, 0);
}

// HYPOTHESIS: the argument points at a state word that fn_006cbb10 eventually clears.
// FUNCTION: STARFLEETOP 0x006cb900
void fn_006cb900(int *state)
{
	while (*state != 0)
	{
		fn_006cbb10(state);
		fn_006bf550(10);
	}
}
