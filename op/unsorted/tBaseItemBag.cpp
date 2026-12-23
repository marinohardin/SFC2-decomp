//	tBaseItemBag.cpp: tBaseItemBag's out-of-line members.

#include "Tiger/tBag.h"


// MATCH-ONLY: the same inline helper as in Tiger/tBag.cpp, repeated because the constructor
// here inlines it and the header does not define it.
inline void tBaseItemBag::mUpdateMasterConstructorInfo(long delta)
{
	smMasterControl.fTotalConstructorsCalled += (short)delta;
}


// FUNCTION: STARFLEETOP 0x0066d5e0
tBaseItemBag::tBaseItemBag()
{
	mUpdateMasterConstructorInfo(1);
}


// FUNCTION: STARFLEETOP 0x0066d630
void tBaseItemBag::mUpdateMasterMemInfo(long delta)
{
	smMasterControl.fTotalBagSize += delta;

	if (smMasterControl.fLargestTotalBagSize < smMasterControl.fTotalBagSize)
		smMasterControl.fLargestTotalBagSize = smMasterControl.fTotalBagSize;
}
