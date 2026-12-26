//	tMapInfo.h: the data of a mission map, held by tMissionMap at +0x20.
#ifndef tMapInfo_h
#define tMapInfo_h

#include "unsorted/tMissionMap.h"

// HYPOTHESIS: the map's data; the destructor shows 0x10000 map objects at +0x238, and the
// constructor of tMissionMap sets the two words at +0x00 as it sets the map's size.
class tMapInfo
{
public:
	tMapInfo();		// 0x0060e584

	tMapPoint		field_00;
	char			field_04[2];
	// HYPOTHESIS: a count of the entities of kind 7; 0x0060f17f adds one for each it sends.
	short			field_06;
	char			field_08[0x230];
	tMapObjectType	field_238[0x10000];
};

#endif	// tMapInfo_h
