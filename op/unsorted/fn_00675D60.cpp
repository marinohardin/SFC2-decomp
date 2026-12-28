// Unit:      unsorted/fn_00675D60.cpp
// Functions: 0x00675d60 to 0x00675d90, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/tCastMgr.h"

// HYPOTHESIS: the cast manager at 0x00c69100. Other units declare the object as
// c_00c69100_Object; only tCastMgr's constructor, which its initializer calls, gives this class.
// FUNCTION: STARFLEETOP 0x00675d60
tCastMgr g_00c69100;

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x00675d80 is not defined in a unit yet.
void fn_00675d80();

// FUNCTION: STARFLEETOP 0x00675d70
void fn_00675d70()
{
	atexit(fn_00675d80);
}

// HYPOTHESIS: clears the 16 bytes at +0x160.
// FUNCTION: STARFLEETOP 0x00675d90
void tCastMgr::fn_00675d90() throw()
{
	int *p = (int *)field_160;
	p[0] = 0;
	p[1] = 0;
	p[2] = 0;
	p[3] = 0;
}
