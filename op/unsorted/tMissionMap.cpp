// Unit:      unsorted/tMissionMap.cpp
// Functions: 0x0060e67a to 0x0060e747, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tMissionMap.h"

#include "unsorted/tMapInfo.h"

// The implicit destructor of MapObject.h's tMapObjectType, which this unit makes.
// FUNCTION: STARFLEETOP 0x0046bc45 ??1tMapObjectType@@QAE@XZ








// FUNCTION: STARFLEETOP 0x0060e67a
tMissionMap::tMissionMap(void)
	: fOffMapEdge(kObjectOffMapEdge, 0, kObjectOffMapEdge, "")
{
	fInfo = new tMapInfo;
	fInfo->field_00.x = 256;
	fInfo->field_00.y = 256;
	fMapSize.x = 256;
	fMapSize.y = 256;
	fBlackHoleMap = 0;
}

// FUNCTION: STARFLEETOP 0x0060e72b
// FUNCTION: STARFLEETOP 0x0060e747
tMissionMap::~tMissionMap()
{
	delete fInfo;
}
