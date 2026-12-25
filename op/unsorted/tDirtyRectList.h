//	tDirtyRectList.h: name from the exe's RTTI, vftable 0x007b89e8 (one slot, the destructor).

#ifndef tDirtyRectList_h
#define tDirtyRectList_h 1

#include "unsorted/tVisObject.h"

// The deleting destructor 0x006940c0 expands the destructor, which does what the constructor does.
// HYPOTHESIS: the members' types: four shorts and a dword, all cleared.
class tDirtyRectList
{
public:
	tDirtyRectList();	// 0x006940a0
	virtual ~tDirtyRectList();

protected:
	tRect field_04;
	int field_0c;
};

// HYPOTHESIS: 0x10, the end of the last member; no allocation confirms it.
typedef char tDirtyRectList_size_is_0x10[ sizeof( tDirtyRectList ) == 0x10 ? 1 : -1 ];

#endif	// tDirtyRectList_h
