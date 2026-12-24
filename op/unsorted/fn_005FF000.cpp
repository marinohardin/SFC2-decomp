// Unit:      unsorted/fn_005FF000.cpp
// Functions: 0x005ff141 to 0x005ff8c7, 18 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tAccessPointer_0060422e.h"
#include "Common/Thread/SingleAccessWrapper.h"

class tObject_005391b0;

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: two more copies of the access pointer's destructor (0x0060422e); their classes are
// not recovered. Done is folded, so it is named through tAccessPointer_0060422e.
class tAccessPointer_005ff7f4
{
public:
	tOptex	field_00;
	~tAccessPointer_005ff7f4();
};

class tAccessPointer_005ff81f
{
public:
	tOptex	field_00;
	~tAccessPointer_005ff81f();
};

// The SDK's inline tOptex destructor, as in unsorted/tMetaClientPlayerListPanel__tRemoveItem.cpp.
// MATCH-ONLY: the SDK declares no throw(); the build otherwise keeps the unwind state store.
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

// HYPOTHESIS: another copy of the destructor of the SDK's tSingleAccessWrapper<tObject_005391b0>
// (the pointer, then the tOptex); it calls that instance's Delete (0x005ff84a).
class tSingleAccessWrapper_005ff7c5
{
public:
	~tSingleAccessWrapper_005ff7c5();

	void*	fpPointer;
	tOptex	fPointerOptex;
};

// FUNCTION: STARFLEETOP 0x005ff7c5
tSingleAccessWrapper_005ff7c5::~tSingleAccessWrapper_005ff7c5()
{
	((tSingleAccessWrapper<tObject_005391b0>*)this)->Delete();
}

// FUNCTION: STARFLEETOP 0x005ff7f4
tAccessPointer_005ff7f4::~tAccessPointer_005ff7f4()
{
	((tAccessPointer_0060422e*)this)->Done();
}

// FUNCTION: STARFLEETOP 0x005ff81f
tAccessPointer_005ff81f::~tAccessPointer_005ff81f()
{
	((tAccessPointer_0060422e*)this)->Done();
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005ff8af
void fn_005ff8af()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005ff8bb
void fn_005ff8bb()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005ff8c7
void fn_005ff8c7()
{
	atexit(fn_004bd431);
}
