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

// FUNCTION: STARFLEETOP 0x0045361e
void tIndividualShipSystem::vfunction51()
{
    if (vfunction46() != true)
    {
        vfunction81();
        vfunction48(0x40);
    }
}

// FUNCTION: STARFLEETOP 0x00453645
void tIndividualShipSystem::vfunction52()
{
    if (vfunction46() != true)
    {
        vfunction81();
        vfunction47(0x40);
    }
}

// FUNCTION: STARFLEETOP 0x0045366c
void tIndividualShipSystem::vfunction53(int param_1)
{
    if (vfunction46() != true)
    {
        vfunction81();
        vfunction48(param_1 << 6);
    }
}

// FUNCTION: STARFLEETOP 0x0045369b
void tIndividualShipSystem::vfunction54(int param_1)
{
    if (vfunction46() != true)
    {
        vfunction81();
        vfunction47(param_1 << 6);
    }
}

// FUNCTION: STARFLEETOP 0x004536ca
vfunction33_result* tIndividualShipSystem::vfunction33()
{
    if (!field_2c)
    {
        return 0;
    }
    return field_2c->vfunction108();
}
