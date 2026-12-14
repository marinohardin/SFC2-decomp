#include "unsorted/tNode_0042f467.h"

#include <string.h>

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
