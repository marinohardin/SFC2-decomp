//	fn_00723c60_owner.h: the access pointer whose destructor is 0x00723c60.
// Evidence:  its own code and its call in 0x00727d20

#pragma once

#include "unsorted/fn_00429a18_guard.h"

// HYPOTHESIS: the SDK defines tOptex's destructor and Leave inline; the two destructors below
// expand both.
// MATCH-ONLY: under names of their own, because 0x00723700 calls the game's copies (0x004296c8,
// 0x004297fa), which this unit may not emit again.
class fn_00723c60_access : public tOptex
{
public:
	void LeaveInline()
	{
		if (fUse != tThreadState::kIgnoreThreadObject) {
			if (fUseCriticalSections) {
				::LeaveCriticalSection(&fpSharedInfo->fCriticalSection);
			} else {
				--fpSharedInfo->fRecurseCount;
				if (fpSharedInfo->fRecurseCount > 0) {
					::InterlockedDecrement(&fpSharedInfo->fLockCount);
				} else {
					fpSharedInfo->fThreadId = 0;
					if (::InterlockedDecrement(&fpSharedInfo->fLockCount) > 0)
						::SetEvent(fEvent);
				}
			}
		}
	}
};

class fn_00723c60_optex : public fn_004296c8_optex
{
public:
	void Enter() { ( (tOptex*)this )->Enter(); }
	void Leave() { ( (fn_00723c60_access*)this )->LeaveInline(); }
};

// HYPOTHESIS: the owner and the node are unknown; the shape (an optex, a flag and a node that holds
// another optex at +4) is the only evidence.
class fn_00723c60_node
{
public:
	int f00;
	fn_00723c60_optex fOptex;
};

class fn_00723c60_owner
{
public:
	~fn_00723c60_owner();

	fn_00723c60_optex fOptex;
	int f14;
	fn_00723c60_node* f18;
};
