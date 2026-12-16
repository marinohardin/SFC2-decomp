// Unit:      unsorted/tEntityControl.cpp
// Functions: 0x004218c2 to 0x004218f0, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tEntityControl.h"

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
