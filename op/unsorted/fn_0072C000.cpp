// Unit:      unsorted/fn_0072C000.cpp
// Functions: 0x0072c080 to 0x0072cec0, 13 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "Common/Thread/Optex.h"

// MATCH-ONLY: <new> declares operator delete as not throwing, so the destructors store no state
// before they destroy fOptex.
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

// HYPOTHESIS: the owners and the node are unknown; the shape (that of STARFLEETOP 0x00725890: an optex, a flag
// and a node that holds another optex at +4) is the only evidence.
class fn_0072c840_node
{
public:
	int f00;
	tOptex fOptex;
};

class fn_0072c840_owner
{
public:
	~fn_0072c840_owner();

	tOptex fOptex;
	int f14;
	fn_0072c840_node* f18;
};

// FUNCTION: STARFLEETOP 0x0072c840
fn_0072c840_owner::~fn_0072c840_owner()
{
	fOptex.Enter();
	if (f14)
	{
		f18->fOptex.Leave();
		f14 = 0;
	}
	fOptex.Leave();
}

class fn_0072c990_owner
{
public:
	~fn_0072c990_owner();

	tOptex fOptex;
	int f14;
	fn_0072c840_node* f18;
};

// FUNCTION: STARFLEETOP 0x0072c990
fn_0072c990_owner::~fn_0072c990_owner()
{
	fOptex.Enter();
	if (f14)
	{
		f18->fOptex.Leave();
		f14 = 0;
	}
	fOptex.Leave();
}

class fn_0072cc20_owner
{
public:
	~fn_0072cc20_owner();

	tOptex fOptex;
	int f14;
	fn_0072c840_node* f18;
};

// FUNCTION: STARFLEETOP 0x0072cc20
fn_0072cc20_owner::~fn_0072cc20_owner()
{
	fOptex.Enter();
	if (f14)
	{
		f18->fOptex.Leave();
		f14 = 0;
	}
	fOptex.Leave();
}

class fn_0072cd70_owner
{
public:
	~fn_0072cd70_owner();

	tOptex fOptex;
	int f14;
	fn_0072c840_node* f18;
};

// FUNCTION: STARFLEETOP 0x0072cd70
fn_0072cd70_owner::~fn_0072cd70_owner()
{
	fOptex.Enter();
	if (f14)
	{
		f18->fOptex.Leave();
		f14 = 0;
	}
	fOptex.Leave();
}

class fn_0072cec0_owner
{
public:
	~fn_0072cec0_owner();

	tOptex fOptex;
	int f14;
	fn_0072c840_node* f18;
};

// FUNCTION: STARFLEETOP 0x0072cec0
fn_0072cec0_owner::~fn_0072cec0_owner()
{
	fOptex.Enter();
	if (f14)
	{
		f18->fOptex.Leave();
		f14 = 0;
	}
	fOptex.Leave();
}
