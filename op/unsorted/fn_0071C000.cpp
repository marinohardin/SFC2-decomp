// Unit:      unsorted/fn_0071C000.cpp
// Functions: 0x0071c040 to 0x0071c7b0, 10 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "Common/Thread/Thread.h"
#include "Common/Thread/Optex.h"

#include <new>

// HYPOTHESIS: the SDK defines tOptex's destructor and Leave inline; the unit expands both.
inline tOptex::~tOptex()
{
	if (fUse != tThreadState::kIgnoreThreadObject) {
		if (fUseCriticalSections && fpSharedInfo != NULL)
			::DeleteCriticalSection(&fpSharedInfo->fCriticalSection);
		if (fEvent != NULL)
			::CloseHandle(fEvent);
		if (fFileMapping == NULL) {
			delete fpSharedInfo;
		} else {
			::UnmapViewOfFile(fpSharedInfo);
			::CloseHandle(fFileMapping);
		}
	}
}

inline void tOptex::Leave()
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

// HYPOTHESIS: the owner and the node are unknown; the shape (an optex, a flag and a node that holds
// another optex at +4) is the only evidence.
class fn_0071c2f0_node
{
public:
	int f00;
	tOptex fOptex;
};

class fn_0071c2f0_owner
{
public:
	~fn_0071c2f0_owner();

	tOptex fOptex;
	int f14;
	fn_0071c2f0_node* f18;
};

// FUNCTION: STARFLEETOP 0x0071c2f0
fn_0071c2f0_owner::~fn_0071c2f0_owner()
{
	fOptex.Enter();
	if (f14)
	{
		f18->fOptex.Leave();
		f14 = 0;
	}
	fOptex.Leave();
}

// HYPOTHESIS: the owner and the node are unknown; the shape (an optex, a flag and a node that holds
// another optex at +4) is the only evidence.
class fn_0071c440_node
{
public:
	int f00;
	tOptex fOptex;
};

class fn_0071c440_owner
{
public:
	~fn_0071c440_owner();

	tOptex fOptex;
	int f14;
	fn_0071c440_node* f18;
};

// FUNCTION: STARFLEETOP 0x0071c440
fn_0071c440_owner::~fn_0071c440_owner()
{
	fOptex.Enter();
	if (f14)
	{
		f18->fOptex.Leave();
		f14 = 0;
	}
	fOptex.Leave();
}

// HYPOTHESIS: the owner and the node are unknown; the shape (an optex, a flag and a node that holds
// another optex at +4) is the only evidence.
class fn_0071c590_node
{
public:
	int f00;
	tOptex fOptex;
};

class fn_0071c590_owner
{
public:
	~fn_0071c590_owner();

	tOptex fOptex;
	int f14;
	fn_0071c590_node* f18;
};

// FUNCTION: STARFLEETOP 0x0071c590
fn_0071c590_owner::~fn_0071c590_owner()
{
	fOptex.Enter();
	if (f14)
	{
		f18->fOptex.Leave();
		f14 = 0;
	}
	fOptex.Leave();
}

// MATCH-ONLY: the <short> instance is written as a specialization: Thread.h's template definition
// carries the <long> instance's claims, and only one instance can be claimed there. No other unit
// uses the <short> one.
// FUNCTION: STARFLEETOP 0x0071c6e0
// FUNCTION: STARFLEETOP 0x0071c700
tInterlockedScalar<short>::~tInterlockedScalar()
{
}

// MATCH-ONLY: the constructor this instantiates references the vftable, so the unit emits the
// deleting destructor claimed above.
template class tInterlockedScalar< short >;
