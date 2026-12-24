//	tDynamicMemoryFreeList.h: tDynamicMemoryFreeList, the list whose members link themselves.
// Evidence:  its functions are in Tiger/tdistriblists.cpp; the original header is not known.

#ifndef tDynamicMemoryFreeList_h
#define tDynamicMemoryFreeList_h 1

#include "unsorted/tListMember.h"

// The class of the member at 0x1a4, from its vftable (0x007958b0) and the slot names the
// analysis gives it; only the slot order is known, not the parameter types.
class tDynamicMemoryFreeList
{
public:
	// HYPOTHESIS: inline, clearing the count before the links: 0x00437153 holds it.
	tDynamicMemoryFreeList() { field_0xc = 0; field_0x4 = 0; field_0x8 = 0; }
	// HYPOTHESIS: an inline destructor that empties the list; the destructor 0x00413de0
	// stores this vftable and calls mClearList (slot 18) directly for the member at 0x1a4.
	virtual ~tDynamicMemoryFreeList();
	virtual void vfunction2();
	virtual void *vfunction3() { return field_0x4; }	// HYPOTHESIS: the first member; 0x00413614 walks the list from it
	virtual tListMember *vfunction4();	// HYPOTHESIS: the last member; 0x006267b0 wraps to it
	virtual tListMember *mGetPreviousListMember(tListMember *aMember);
	virtual tListMember *mGetNextListMember(tListMember *aMember);
	virtual tListMember *mGetPreviousCircularListMember(tListMember *aMember);
	virtual tListMember *mGetNextCircularListMember(tListMember *aMember);
	virtual tListMember *mGetListMemberAtThisIndex(long index);
	virtual unsigned char mAddToFrontOfList(tListMember *aMember);
	virtual unsigned char mAddToBackOfList(tListMember *aMember);
	virtual unsigned char mInsertAfterListMember(tListMember *aListMember, tListMember *aMember);
	virtual unsigned char mInsertBeforeListMember(tListMember *aMember, tListMember *aListMember);
	virtual unsigned char mRemoveFromList(tListMember *aMember);
	virtual unsigned char mIsListMember(tListMember *aMember);
	virtual bool vfunction16();
	virtual long vfunction17() { return field_0xc; }	// HYPOTHESIS: the member count; 0x0043666d returns field_0xc
	virtual long mGetZeroIndexedListMemberPosition(tListMember *aMember);
	virtual void mClearList();
	virtual void mDeleteListMembers();
	virtual void vfunction21();
	virtual void mDumpList();

	// HYPOTHESIS: first member, last member and member count, from mAddToFrontOfList (0x00626810).
	tListMember *field_0x4;
	tListMember *field_0x8;
	long field_0xc;
};

// The original also holds an instance (0x00407cf1, with its deleting destructor 0x00407d14),
// claimed here; one definition, the same in every unit, so every copy is a COMDAT any will do.
// FUNCTION: STARFLEETOP 0x00407d14
// FUNCTION: STARFLEETOP 0x00407cf1
inline tDynamicMemoryFreeList::~tDynamicMemoryFreeList() { mClearList(); }

#endif
