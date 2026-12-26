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

// FUNCTION: STARFLEETOP 0x0060f2d9
tPoint3 tMissionMap::fn_0060f2d9(tMapPoint aSquare)
{
	tPoint3 location;
	if (fInfo->field_00.y == 256 && fInfo->field_00.x == 256)
	{
		location.y = (128 - aSquare.x) * 16;
		location.x = (aSquare.y - 128) * 16;
	}
	else
	{
		location.y = (fInfo->field_00.y / 2 - aSquare.x) * 100;
		location.x = (aSquare.y - fInfo->field_00.x / 2) * 100;
	}
	location = tPoint3(-location.x, location.y, 0.0f);
	return location;
}

// 1.5 * 2^23: adding it rounds a float and leaves the integer in the low mantissa bits.
static const float kFloatToInt = 12582912.0f;	// 0x007b6498

// FUNCTION: STARFLEETOP 0x0060f35f
tMapPoint tMissionMap::fn_0060f35f(tPoint3 aLocation)
{
	float x;
	float y;
	if (fInfo->field_00.y == 256 && fInfo->field_00.x == 256)
	{
		x = aLocation.x * 0.0625 + kFloatToInt;
		y = aLocation.y * 0.0625 + kFloatToInt;
	}
	else
	{
		x = aLocation.x * 0.01 + kFloatToInt;
		y = aLocation.y * 0.01 + kFloatToInt;
	}
	x = -x;
	tMapPoint square;
	square.x = (short)(fInfo->field_00.y / 2 - *(int *)&y);
	square.y = (short)(fInfo->field_00.x / 2 - *(int *)&x);
	return square;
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
