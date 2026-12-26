// Unit:      unsorted/fn_006BE000.cpp
// Functions: 0x006be010 to 0x006bee50, 16 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <winsock.h>

// FUNCTION: STARFLEETOP 0x006be010
int fn_006be010(int *profile)
{
	return profile && !profile[3] && !profile[2] && !profile[6] && !profile[4];
}
