// Unit:      unsorted/tTacticalSubStateMan.cpp
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)

#include "unsorted/tTacticalSubStateMan.h"

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: arranges at exit the empty cleanup at 0x004bd431 for a static whose initializer has
// no code of its own.
// FUNCTION: STARFLEETOP 0x004bc905
void fn_004bc905()
{
	atexit(fn_004bd431);
}

// FUNCTION: STARFLEETOP 0x004bc911
tTacticalSubStateMan::tTacticalSubStateMan()
{
	m_04 = 0;
}

// FUNCTION: STARFLEETOP 0x004bc91e
void tTacticalSubStateMan::vfunction6(int param_1)
{
	vfunction4(vfunction5(param_1));
}

// The base destructor is inline, in unsorted/tSSMan.h.

// FUNCTION: STARFLEETOP 0x004bc936
// FUNCTION: STARFLEETOP 0x004bc952
tTacticalSubStateMan::~tTacticalSubStateMan()
{
}
