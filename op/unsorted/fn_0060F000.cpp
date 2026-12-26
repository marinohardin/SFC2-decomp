// Unit:      unsorted/fn_0060F000.cpp
// Functions: 0x0060f200 to 0x0060f55f, 7 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tMapInfo.h"
#include "unsorted/tMissionMap.h"

// FUNCTION: STARFLEETOP 0x0060f200
void tMissionMap::fn_0060f200(int aIndex, tMapPoint aSquare)
{
	fInfo->field_210[aIndex]++;
	if (fInfo->field_210[aIndex] == 1)
		fInfo->field_f8[aIndex] = fn_0060f2d9(aSquare);
}

// FUNCTION: STARFLEETOP 0x0060f257
tPoint3 tMissionMap::fn_0060f257(long aIndex, bool *aFound)
{
	*aFound = fInfo->field_1e8[aIndex] != 0;
	return fInfo->field_08[aIndex];
}

// FUNCTION: STARFLEETOP 0x0060f295
tPoint3 tMissionMap::fn_0060f295(long aIndex, bool *aFound)
{
	*aFound = fInfo->field_210[aIndex] != 0;
	return fInfo->field_f8[aIndex];
}

// FUNCTION: STARFLEETOP 0x0060f55f
tMapPoint tMissionMap::fn_0060f55f(const fn_005298b0_Object& aObject)
{
	tMapPoint square;
	for (square.y = 0; square.y < fInfo->field_00.x; square.y++)
	{
		for (square.x = 0; square.x < fInfo->field_00.y; square.x++)
		{
			if (((const fn_005298b0_Object &)fInfo->field_238[square.x * 256 + square.y]).fn_00529937(aObject))
				return square;
		}
	}
	square.x = -1;
	square.y = -1;
	return square;
}
