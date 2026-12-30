// Unit:      unsorted/tMissionMap_0060E7A5.cpp
// Functions: 0x0060e7a5 to 0x0060e9bc, 5 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tMissionMap.h"
#include "unsorted/tMapInfo.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tObject_008f5170.h"

extern tEntityMgr g_008e1060;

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

// Whether a square is free: it is empty, no sun or planet lies within three squares of it, and no
// physical entity of certain kinds is in range of its place.
// FUNCTION: STARFLEETOP 0x0060e817
bool tMissionMap::fn_0060e817(long a1, long a2)
{
	if (mGetMapData(a1, a2).fObjectType != kObjectEmptySpace)
		return false;

	for (long x = a1 - 3; x <= a1 + 3; x++)
	{
		for (long y = a2 - 3; y <= a2 + 3; y++)
		{
			eMapObjectType type = mGetMapData(x, y).fObjectType;
			if (type == kObjectSun || type == kObjectPlanet)
				return false;
		}
	}

	tMapPoint square;
	square.x = (short)a1;
	square.y = (short)a2;
	tPoint3 position;
	position = g_0090b734->dc_ConvertSquareToLocation(square);
	std::vector<tPhysicalEntity *> *list = gObject_008f5170.fn_004255b5(position, 500.0f);
	for (std::vector<tPhysicalEntity *>::iterator i = list->begin(); i != list->end(); i++)
	{
		tEntity *entity = (tEntity *)g_008e1060.fn_00424a24((tEntity *)*i);
		if (entity && (entity->fProperties & 8))
		{
			if ((entity->fClassification & 0x8200) || (entity->fClassification & 8))
				return false;
		}
	}
	return true;
}

// Finds a free square, going round the given one in a widening spiral.
// FUNCTION: STARFLEETOP 0x0060e904
tMapPoint tMissionMap::fn_0060e904(long a1, long a2)
{
	int left = 0;
	int direction = 0;
	int length = 2;
	int dx;
	int dy;
	tMapPoint square;
	square.x = (short)a1;
	square.y = (short)a2;
	while (!fn_0060e817(square.x, square.y))
	{
		if (left == 0)
		{
			if (direction > 3)
			{
				length += 2;
				direction = 0;
			}
			switch (direction)
			{
			case 2:
				dx = -1;
				dy = 0;
				break;
			case 1:
				dx = 0;
				dy = 1;
				break;
			case 0:
			case 3:
				dx = 0;
				dy = -1;
				break;
			}
			left = length;
		}
		square.x += dx;
		square.y += dy;
		if (left == length)
		{
			if (direction == 0)
			{
				dx = 1;
				dy = 0;
			}
			direction++;
		}
		left--;
	}
	return square;
}

// FUNCTION: STARFLEETOP 0x0060e9bc
const tMapObjectType& tMissionMap::mGetMapData(tPoint3 locationIn3D)
{
	tMapPoint square = dc_ConvertLocationToSquare(locationIn3D);
	return mGetMapData(square.x, square.y);
}
