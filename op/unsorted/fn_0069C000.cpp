// Unit:      unsorted/fn_0069C000.cpp
// Functions: 0x0069c250 to 0x0069cfaa in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define tvectormath_all_members
#include "Tiger/tvectormath.h"

// FUNCTION: STARFLEETOP 0x0069c250
void tMatrix::mIdentity(void)
{
	fM[0][0] = 1.0f;	fM[0][1] = 0.0f;	fM[0][2] = 0.0f;	fM[0][3] = 0.0f;
	fM[1][0] = 0.0f;	fM[1][1] = 1.0f;	fM[1][2] = 0.0f;	fM[1][3] = 0.0f;
	fM[2][0] = 0.0f;	fM[2][1] = 0.0f;	fM[2][2] = 1.0f;	fM[2][3] = 0.0f;
	fM[3][0] = 0.0f;	fM[3][1] = 0.0f;	fM[3][2] = 0.0f;	fM[3][3] = 1.0f;
	fIdentity = kTrue;
}

// FUNCTION: STARFLEETOP 0x0069c920
void tMatrix::mForceTranslate(const float x, const float y, const float z)
{
	fM[0][3] = x;
	fM[1][3] = y;
	fM[2][3] = z;
	fIdentity = kFalse;
}

// FUNCTION: STARFLEETOP 0x0069c940
void tMatrix::mPostTranslate(const float x, const float y, const float z)
{
	fM[0][3] += x;
	fM[1][3] += y;
	fM[2][3] += z;
	fIdentity = kFalse;
}
