// Unit:      unsorted/fn_0060E7A5.cpp
// Functions: 0x0060e7a5 to 0x0060e9bc, 5 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tMissionMap.h"
#include "unsorted/tMapInfo.h"

// Sets the size of the map, at most 256 each way.
// FUNCTION: STARFLEETOP 0x0060e7a5
void tMissionMap::fn_0060e7a5(long a1, long a2)
{
	if (a1 <= 256 && a2 <= 256)
	{
		fInfo->field_00.x = (short)a1;
		fInfo->field_00.y = (short)a2;
		fMapSize.x = (short)a2;
		fMapSize.y = (short)a1;
	}
}

// FUNCTION: STARFLEETOP 0x0060e7d9
const tMapObjectType& tMissionMap::mGetMapData(long x, long y)
{
	if (x >= 0 && x < fInfo->field_00.y && y >= 0 && y < fInfo->field_00.x)
		return fInfo->field_238[x * 256 + y];
	return *(const tMapObjectType *)&fOffMapEdge;
}
