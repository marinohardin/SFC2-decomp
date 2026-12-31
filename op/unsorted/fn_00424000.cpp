// Unit:      unsorted/fn_00424000.cpp
// Profile:   game-release (harness/units.json)

#define tEntityNameManager_CONSTRUCTOR
#include "unsorted/tEntityNameManager.h"

// HYPOTHESIS: the global name manager; its own name is not known. The atexit pieces of the same
// definition (0x00424ce4, 0x00424cf0) lie in unsorted/tEntityNameManager.cpp's range.
// FUNCTION: STARFLEETOP 0x00424b5a
tEntityNameManager g_008f5118;

// FUNCTION: STARFLEETOP 0x00424b64
tEntityNameManager::tEntityNameManager()
	: tStrMgrCore(0)
{
	field_44[0] = 0;
}
