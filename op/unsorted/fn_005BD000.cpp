// Unit:      unsorted/fn_005BD000.cpp
// Functions: 0x005bd0a6 to 0x005bde4e, 28 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <vector>

#include "Common/Thread/SingleAccessWrapper.h"
#include "unsorted/tChatChannel.h"

// HYPOTHESIS: the wrapped type is std::vector< tChatChannel >; the pointee's destructor
// 0x005bd3db steps by 0x2c.
template<> void tSingleAccessWrapper<std::vector<tChatChannel> >::Delete();

// The game's out-of-line copy of the SDK's inline destructor.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// HYPOTHESIS: the rebuilt body stores a -1 unwind state the original does not; the original's
// copy is of the inline destructor, which this unit has no use of yet.
// FUNCTION: STARFLEETOP 0x005bd25d
template<> tSingleAccessWrapper<std::vector<tChatChannel> >::~tSingleAccessWrapper()
{
	Delete();
}

// MATCH-ONLY: the SDK's Delete, written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x005bd28c
template<> void tSingleAccessWrapper<std::vector<tChatChannel> >::Delete()
{
	fPointerOptex.Enter();
	if( fpPointer )
	{
		delete fpPointer;
		fpPointer = 0;
	}
	fPointerOptex.Leave();
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
int fn_005bd808(int, int, int);

// FUNCTION: STARFLEETOP 0x005bd7f5
int fn_005bd7f5(int a1, int a2)
{
	return fn_005bd808(a1, a2, 0);
}
