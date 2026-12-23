// Unit:      unsorted/twDisplayMgr.cpp
// Functions: 0x006b9000 to 0x006b9210, 7 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <windows.h>
#include <new>    // declares operator delete as throw(): the destructor has no unwind frame

#include "unsorted/twDisplayMgr.h"

// FUNCTION: STARFLEETOP 0x006b9020
// FUNCTION: STARFLEETOP 0x006b9040
twDisplayMgr::~twDisplayMgr()
{
	if (field_0xc) {
		delete [] field_0xc;
		field_0xc = 0;
	}
	field_0x8 = 0;

	if (field_0x4) {
		field_0x4 = 0;
		ChangeDisplaySettings(NULL, 0);
	}
}

// FUNCTION: STARFLEETOP 0x006b9170
void twDisplayMgr::mDone()
{
	if (field_0xc) {
		delete [] field_0xc;
		field_0xc = 0;
	}
	field_0x8 = 0;

	if (field_0x4) {
		field_0x4 = 0;
		ChangeDisplaySettings(NULL, 0);
	}
}
