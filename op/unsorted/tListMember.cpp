#include "unsorted/tListMember.h"
#include "unsorted/tDynamicMemoryFreeListViaHandles.h"
// FUNCTION: STARFLEETOP 0x004088cd
void tListMember::vfunction2()
{
    mPrevious = 0;
    mNext = 0;
}

// FUNCTION: STARFLEETOP 0x004088d6
long tDynamicMemoryFreeListViaHandles::mGetLastListMemberHandle()	// slot 4 of its vftable; shared by the linker
{
    return field_0x8;
}

// FUNCTION: STARFLEETOP 0x004088da
void tListMember::vfunction6(tListMember *aMember)
{
    mPrevious = aMember;
}

// MATCH-ONLY: never called; with inlining off it makes VC6 emit the vtable, its deleting
// destructor (which expands the inline destructor) and the destructor itself.
#pragma inline_depth(0)
void fn_004088e4_use()
{
    tListMember member;
}
#pragma inline_depth()
