// Unit:      unsorted/tEntityNameManager.cpp
// Profile:   game-release (harness/units.json)

// The class is in unsorted/tEntityNameManager.h; empty lines keep the line numbers.
#include "unsorted/tEntityNameManager.h"
#include "unsorted/fn_00424d28_class.h"














// FUNCTION: STARFLEETOP 0x00424c81
// FUNCTION: STARFLEETOP 0x00424c9d
tEntityNameManager::~tEntityNameManager()
{
	fn_00424d0d();
}

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit call for a global; neither the global nor its class is identified.
void fn_00424cf0();

// FUNCTION: STARFLEETOP 0x00424ce4
void fn_00424ce4()
{
	atexit(fn_00424cf0);
}

// HYPOTHESIS: a member of this class: it sits among its functions, reads the untouched bytes at
// +0x44 as a flag and calls vtable slot 3, mLoadStringFile's file-name form.
// FUNCTION: STARFLEETOP 0x00424cfa
void tEntityNameManager::fn_00424cfa()
{
	if (!field_44[0])
		mLoadStringFile("assets/strings/shipnames.txt", false);
}

// HYPOTHESIS: the clear at 0x00424d28 is declared on its own class, so this object is cast to it.
// FUNCTION: STARFLEETOP 0x00424d0d
void tEntityNameManager::fn_00424d0d()
{
	if (field_44[0])
	{
		((fn_00424d28_class *)this)->fn_00424d28();
		field_44[0] = 0;
		tStrMgrCore::mDone();
	}
}
