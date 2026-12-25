// Unit:      unsorted/tMissionMap.cpp
// Functions: 0x0060e67a to 0x0060e747, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tMissionMap.h"

// HYPOTHESIS: the map's data; the destructor shows 0x10000 map objects at +0x238, and the
// constructor of tMissionMap sets the two words at +0x00 as it sets the map's size.
class tMapInfo
{
public:
	tMapInfo();		// 0x0060e584

	tMapPoint		field_00;
	char			field_04[0x234];
	tMapObjectType	field_238[0x10000];
};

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
