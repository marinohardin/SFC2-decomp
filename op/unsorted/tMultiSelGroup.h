//	tMultiSelGroup.h: tMultiSelGroup, a group of which several members can be selected.
// Evidence:  class (RTTI: vftable 0x007a1ef8; original file unknown)

#ifndef tMultiSelGroup_h
#define tMultiSelGroup_h 1

#include "unsorted/tVisGroup.h"

// HYPOTHESIS: its maker (0x004bedc4) allocates 0xd4 bytes and runs tVisGroup's constructor, so it
// is a tVisGroup that adds no member.
class tMultiSelGroup : public tVisGroup
{
public:
	char fn_004bee26(int n);
	void fn_004bee67(int n);
	void fn_004beea7(int n);
	// HYPOTHESIS: select and clear every child (0x004bef1a's caller is 0x00491e52).
	void fn_004beee7();
	void fn_004bef1a();
};

typedef char tMultiSelGroup_size_is_0xd4[ sizeof( tMultiSelGroup ) == 0xd4 ? 1 : -1 ];

#endif	// tMultiSelGroup_h
