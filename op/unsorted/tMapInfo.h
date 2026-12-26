//	tMapInfo.h: the data of a mission map, held by tMissionMap at +0x20.
#ifndef tMapInfo_h
#define tMapInfo_h

#include "unsorted/tMissionMap.h"
#include "Tiger/tvectormath.h"

// HYPOTHESIS: the map's data; the destructor shows 0x10000 map objects at +0x238, and the
// constructor of tMissionMap sets the two words at +0x00 as it sets the map's size.
class tMapInfo
{
public:
	tMapInfo();		// 0x0060e584

	tMapPoint		field_00;
	short			field_04;
	// HYPOTHESIS: a count of the entities of kind 7; 0x0060f17f adds one for each it sends.
	short			field_06;
	// HYPOTHESIS: four tables of 0x14 entries; the constructor clears them together.
	tPoint3			field_08[0x14];
	tPoint3			field_f8[0x14];
	short			field_1e8[0x14];
	short			field_210[0x14];
	// HYPOTHESIS: fn_005298b0_Object is tMapObjectType under a placeholder name: the constructor
	// builds the array with 0x005298b0, which is claimed on that class.
	// MATCH-ONLY: only fn_0060E584.cpp, which defines the constructor, sees that name here.
#ifdef tMapPoint_constructor
	fn_005298b0_Object	field_238[0x10000];
#else
	tMapObjectType	field_238[0x10000];
#endif
};

#endif	// tMapInfo_h
