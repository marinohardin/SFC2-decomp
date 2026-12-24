// Unit:      unsorted/tMissionMap.cpp
// Functions: 0x0060e67a to 0x0060e747, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tMissionMap.h"

// HYPOTHESIS: the map's data; the destructor shows only 0x10000 map objects at +0x238.
class tMapInfo
{
public:
	char			field_00[0x238];
	tMapObjectType	field_238[0x10000];
};

// FUNCTION: STARFLEETOP 0x0060e72b
// FUNCTION: STARFLEETOP 0x0060e747
tMissionMap::~tMissionMap()
{
	delete fInfo;
}
