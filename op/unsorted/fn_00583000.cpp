// Unit:      unsorted/fn_00583000.cpp
// Functions: 0x00583110 to 0x005838b1, 14 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_00583281_owner
{
public:
	int fn_00583281(int a1);
	int fn_005835f2(int, int, int);

	char	pad00[0x8];
	int	m_8;
};

// FUNCTION: STARFLEETOP 0x00583281
int fn_00583281_owner::fn_00583281(int a1)
{
	return fn_005835f2(m_8, 1, a1);
}

#include "Common/Thread/SingleAccessWrapper.h"

class tObject_005391b0;

// MATCH-ONLY: the destructor restated with throw(), as unsorted/fn_0059A000.cpp does: the original
// stores no try state before calling it. Its body is the one at 0x004296c8.
inline tOptex::~tOptex() throw()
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

// HYPOTHESIS: a pointer at +0 and a tOptex at +4 whose cleanup is the Delete of
// tSingleAccessWrapper<tObject_005391b0> (0x005ff84a).
class fn_00583855_object
{
public:
	~fn_00583855_object();

	tObject_005391b0 *m_00;
	tOptex m_04;
};

// FUNCTION: STARFLEETOP 0x00583855
fn_00583855_object::~fn_00583855_object()
{
	((tSingleAccessWrapper<tObject_005391b0> *)this)->Delete();
}

#include <new>

#include "unsorted/tMissionProfile.h"

// HYPOTHESIS: the class whose copy constructor is 0x00529d55; only that member is needed here.
class fn_00529d55_elem
{
public:
	fn_00529d55_elem(const fn_00529d55_elem& other);
};

// HYPOTHESIS: the library allocator's construct() instantiation for the class above.
// FUNCTION: STARFLEETOP 0x00583884
void fn_00583884(fn_00529d55_elem* _P, const fn_00529d55_elem& _V)
{
	new ((void*)_P) fn_00529d55_elem(_V);
}

// HYPOTHESIS: the library allocator's construct() instantiation for tMissionInfo.
// FUNCTION: STARFLEETOP 0x005838b1
void fn_005838b1(tMissionProfile::tMissionInfo* _P, const tMissionProfile::tMissionInfo& _V)
{
	new ((void*)_P) tMissionProfile::tMissionInfo(_V);
}
