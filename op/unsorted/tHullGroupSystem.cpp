//	tHullGroupSystem.cpp: tHullGroupSystem, the group of the ship's hull systems.
// Unit:      unsorted/tHullGroupSystem.cpp
// Functions: 0x00439cf3 to 0x00439e55, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tHullGroupSystem.h"
#include "unsorted/tHullSystem.h"
#include "unsorted/tIndividualShipSystemList.h"

// FUNCTION: STARFLEETOP 0x00439cf3
tHullGroupSystem::tHullGroupSystem(fn_owner_type* param_1, int param_2, int* param_3, int param_4)
{
    field_28 = param_2;
    field_2c = param_1;
    field_0c = 0x42;
    field_1c = 0x14;
    field_24 = new tIndividualShipSystemList;
    field_58 = 0;
    field_60 = 0;
    field_5c = 0;

    for (int i = 0; i < param_4; i++)
    {
        switch (param_3[3])
        {
        case 0x43:
            field_58 = new tHullSystem(param_1, (int)this, param_3, 1);
            field_24->vfunction22(field_58);
            break;
        case 0x45:
            field_5c = new tHullSystem(param_1, (int)this, param_3, 1);
            field_24->vfunction22(field_5c);
            break;
        case 0x44:
            field_60 = new tHullSystem(param_1, (int)this, param_3, 1);
            field_24->vfunction22(field_60);
            break;
        }
        param_3 += 5;
    }
}

// FUNCTION: STARFLEETOP 0x00439e39
// MATCH-ONLY: the scalar deleting destructor is compiler-generated and nothing here defines a
// destructor to stack it on, so it is written out as a member.
tHullGroupSystem* tHullGroupSystem::scalar_deleting_destructor( unsigned char flags )
{
    this->tHullGroupSystem::~tHullGroupSystem();
    if( flags & 1 )
        ::operator delete( this );
    return this;
}

// FUNCTION: STARFLEETOP 0x00439e55
tHullGroupSystem::~tHullGroupSystem()
{
}
