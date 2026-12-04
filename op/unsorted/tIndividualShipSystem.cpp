// Unit:      unsorted/tIndividualShipSystem.cpp
// Functions: 0x004533e2 to 0x00453b5c, 37 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tIndividualShipSystem.h"
#include "unsorted/tIndividualShipSystemList.h"

// FUNCTION: STARFLEETOP 0x00453455
// FUNCTION: STARFLEETOP 0x00453471
tIndividualShipSystem::~tIndividualShipSystem()
{
    if (field_24)
    {
        field_24->vfunction24();
        delete field_24;
        field_24 = 0;
    }
}
