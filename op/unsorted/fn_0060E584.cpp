// Unit:      unsorted/fn_0060E584.cpp
// Functions: 0x0060e584 to 0x0060e584, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#define tMapPoint_constructor
#include "unsorted/tMapInfo.h"
#include "Tiger/tvectormath.h"

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x0060e561
void fn_0060e561()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: a global tMatrix at 0x00c3ac48; its name is not known.
// FUNCTION: STARFLEETOP 0x0060e572
tMatrix g_00c3ac48;

// An empty map of 256 by 256 squares.
// FUNCTION: STARFLEETOP 0x0060e584
tMapInfo::tMapInfo()
	: field_00(256, 256), field_04(0), field_06(0)
{
	int i;
	for (i = 0; i < 0x14; i++)
	{
		field_08[i].mSet(0.0f, 0.0f, 0.0f);
		field_f8[i].mSet(0.0f, 0.0f, 0.0f);
		field_1e8[i] = 0;
		field_210[i] = 0;
	}

	for (i = 0; i < 256; i++)
	{
		for (int j = 0; j < 256; j++)
		{
			field_238[i * 256 + j].fObjectType = kObjectEmptySpace;
			field_238[i * 256 + j].fSubType = 0;
			field_238[i * 256 + j].fSpecRecord = "";
			field_238[i * 256 + j].fTacticalMapIcon = kObjectEmptySpace;
		}
	}
}

// MATCH-ONLY: a macro, because tools/manifest.py reads a definition with parentheses as a function's.
#define MAP_SIZE_00C3AC8C tMapPoint(256, 256)

// HYPOTHESIS: a global map square at 0x00c3ac8c, 256 by 256; its name is not known.
// FUNCTION: STARFLEETOP 0x0060e667
tMapPoint g_00c3ac8c = MAP_SIZE_00C3AC8C;
