// Unit:      unsorted/tEntityNameManager.cpp
// Profile:   game-release (harness/units.json)

// The class is in unsorted/tEntityNameManager.h; empty lines keep the line numbers.
#include "unsorted/tEntityNameManager.h"















// FUNCTION: STARFLEETOP 0x00424c81
// FUNCTION: STARFLEETOP 0x00424c9d
tEntityNameManager::~tEntityNameManager()
{
	fn_00424d0d();
}

// HYPOTHESIS: a member of this class: it sits among its functions, reads the untouched bytes at
// +0x44 as a flag and calls vtable slot 3, mLoadStringFile's file-name form.
// FUNCTION: STARFLEETOP 0x00424cfa
void tEntityNameManager::fn_00424cfa()
{
	if (!field_44[0])
		mLoadStringFile("assets/strings/shipnames.txt", false);
}
