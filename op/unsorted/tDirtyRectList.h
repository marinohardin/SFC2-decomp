//	tDirtyRectList.h: name from the exe's RTTI, vftable 0x007b89e8 (one slot, the destructor).

#ifndef tDirtyRectList_h
#define tDirtyRectList_h 1

#include "unsorted/tVisObject.h"

// 0x006940a0 is the destructor (it returns no this); the deleting one (0x006940c0) expands it.
// HYPOTHESIS: the members' types: four shorts and a dword, all cleared.
#define TDIRTYRECTLIST_OUT_OF_LINE_DESTRUCTOR __declspec(dllexport)
class tDirtyRectList
{
public:
	// MATCH-ONLY: emit the ordinary destructor while expanding it in the deleting one.
	virtual TDIRTYRECTLIST_OUT_OF_LINE_DESTRUCTOR inline ~tDirtyRectList();

protected:
	tRect field_04;
	int field_0c;
};
#undef TDIRTYRECTLIST_OUT_OF_LINE_DESTRUCTOR

// HYPOTHESIS: 0x10, the end of the last member; no allocation confirms it.
typedef char tDirtyRectList_size_is_0x10[ sizeof( tDirtyRectList ) == 0x10 ? 1 : -1 ];

#endif	// tDirtyRectList_h
