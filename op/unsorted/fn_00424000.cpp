// Unit:      unsorted/fn_00424000.cpp
// Profile:   game-release (harness/units.json)

#define tEntityNameManager_CONSTRUCTOR
#include "unsorted/tEntityNameManager.h"

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the exit registration VC6 writes for a global object with an empty destructor
// (the lone `ret` at 0x004bd431). Written as a function: the object's empty initializer has no
// address of its own, so the definition cannot carry the claim.
// FUNCTION: STARFLEETOP 0x00424b44
void fn_00424b44()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the global name manager; its own name is not known. The atexit pieces of the same
// definition (0x00424ce4, 0x00424cf0) lie in unsorted/tEntityNameManager.cpp's range.
// FUNCTION: STARFLEETOP 0x00424cf0
// FUNCTION: STARFLEETOP 0x00424ce4
// FUNCTION: STARFLEETOP 0x00424b5a
tEntityNameManager g_008f5118;

// FUNCTION: STARFLEETOP 0x00424b64
tEntityNameManager::tEntityNameManager()
	: tStrMgrCore(0)
{
	field_44[0] = 0;
}
