#include "unsorted/tNode_0042f467.h"

#include <string.h>

void fn_007364c0(char *aDest, const char *aSource);
void fn_0073a510(char *aString);
extern char g_008f5910[];

// Unit:      unsorted/fn_0042F421.cpp
// Functions: 0x0042f421 to 0x0042f806, 6 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

// FUNCTION: STARFLEETOP 0x0042f421
tNode_0042f467::tNode_0042f467(const char *name, int length)
{
	mNext = 0;
	mName = 0;
	mPoints = 0;
	mCount = 0;
	m10 = 0;
	mName = new char[length + 1];
	if (mName != 0)
	{
		strncpy(mName, name, length);
		mName[length] = 0;
	}
}

// FUNCTION: STARFLEETOP 0x0042f467
tNode_0042f467::~tNode_0042f467()
{
	if (mPoints != 0)
		delete[] mPoints;
	if (mName != 0)
		delete mName;
}

// HYPOTHESIS: a free function with no caller; the name is copied into g_008f5910 first.
// FUNCTION: STARFLEETOP 0x0042f806
bool fn_0042f806(const char *name)
{
	fn_007364c0(g_008f5910, name);
	fn_0073a510(g_008f5910);
	if (strstr(g_008f5910, "hardpoint") || strstr(g_008f5910, "pivot") || strstr(g_008f5910, "sfclod"))
		return true;
	return false;
}
