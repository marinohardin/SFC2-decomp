// Unit:      unsorted/tEntityControl.cpp
// Functions: 0x004218c2 to 0x004218f0, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tEntityControl.h"
#include "Tiger/tvectormath.h"

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the exit registration VC6 writes for a global object with an empty destructor
// (the lone `ret` at 0x004bd431). Written as a function: the object's empty initializer has no
// address of its own, so the definition cannot carry the claim.
// FUNCTION: STARFLEETOP 0x0042189f
void fn_0042189f()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: a global matrix of unknown name; its initializer is tMatrix's default constructor.
// FUNCTION: STARFLEETOP 0x004218b0
tMatrix g_008e0ef0;

// FUNCTION: STARFLEETOP 0x004218c2
tEntityControl::tEntityControl(tEntity *entity)
{
    m_04 = entity;
}

// FUNCTION: STARFLEETOP 0x004218d4
// FUNCTION: STARFLEETOP 0x004218f0
// MATCH-ONLY: empty body is exact; the original's 7 bytes only store the vftable
tEntityControl::~tEntityControl()
{
}
