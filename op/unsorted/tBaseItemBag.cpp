//	tBaseItemBag.cpp: tBaseItemBag's out-of-line members.

#include "Tiger/tBag.h"


// MATCH-ONLY: the same inline helpers as in Tiger/tBag.cpp, repeated because the constructor
// and destructor here inline them and the header does not define them.
inline void tBaseItemBag::mUpdateMasterConstructorInfo(long delta)
{
	smMasterControl.fTotalConstructorsCalled += (short)delta;
}

inline void tBaseItemBag::mUpdateMasterDestructorInfo(long delta)
{
	smMasterControl.fTotalDestructorsCalled += (short)delta;
}


// HYPOTHESIS: the original's deleting destructor calls the global operator delete directly, so
// the class's own one was inlined here and forwards to it.
inline void tBaseItemBag::operator delete(void *ptr)
{
	::operator delete(ptr);
}


// FUNCTION: STARFLEETOP 0x0066d5e0
tBaseItemBag::tBaseItemBag()
{
	mUpdateMasterConstructorInfo(1);
}


// MATCH-ONLY: inline, because the original inlined this into the deleting destructor and the
// unit's profile has no auto-inlining. The out-of-line copy at 0066d620 is therefore not emitted.
// FUNCTION: STARFLEETOP 0x0066d5f0
inline tBaseItemBag::~tBaseItemBag()
{
	mUpdateMasterDestructorInfo(1);
}


// FUNCTION: STARFLEETOP 0x0066d630
void tBaseItemBag::mUpdateMasterMemInfo(long delta)
{
	smMasterControl.fTotalBagSize += delta;

	if (smMasterControl.fLargestTotalBagSize < smMasterControl.fTotalBagSize)
		smMasterControl.fLargestTotalBagSize = smMasterControl.fTotalBagSize;
}
