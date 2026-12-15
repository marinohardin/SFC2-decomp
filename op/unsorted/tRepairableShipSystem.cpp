// Unit:      unsorted/tRepairableShipSystem.cpp
// Functions: 0x0043d3b3 to 0x0043d8b4, 14 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tIndividualShipSystem.h"

// FUNCTION: STARFLEETOP 0x0043d64b
void tRepairableShipSystem::vfunction88()
{
    field_5c |= 0x10;
    field_68 = 0.25f;
}

// FUNCTION: STARFLEETOP 0x0043d657
void tRepairableShipSystem::vfunction51()
{
    vfunction88();
    tIndividualShipSystem::vfunction51();
}

// FUNCTION: STARFLEETOP 0x0043d670
void tRepairableShipSystem::vfunction53(int param_1)
{
    vfunction88();
    tIndividualShipSystem::vfunction53(param_1);
}

// FUNCTION: STARFLEETOP 0x0043d709
int tRepairableShipSystem::vfunction9()
{
    return field_10 >> 7;
}

// FUNCTION: STARFLEETOP 0x0043d710
int tRepairableShipSystem::vfunction10()
{
    return vfunction85();
}

// FUNCTION: STARFLEETOP 0x0043d718
int tRepairableShipSystem::vfunction85()
{
    return (field_10 + 0x40) >> 7;
}
