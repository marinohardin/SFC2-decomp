// Unit:      unsorted/tTacticalSubStateMan.cpp
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)

#include "unsorted/tTacticalSubStateMan.h"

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

// MATCH-ONLY: the base destructor inline, so that the derived one stores only the base vftable,
// as the original's 7 bytes at 0x004bc952 do.
inline tSSMan::~tSSMan()
{
}

// FUNCTION: STARFLEETOP 0x004bc936
// FUNCTION: STARFLEETOP 0x004bc952
tTacticalSubStateMan::~tTacticalSubStateMan()
{
}
