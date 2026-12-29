//	tOfficerGroupSystem_0043A591.cpp: tOfficerGroupSystem's constructor.
// Evidence:  page (RTTI names the class; original file unknown)

#include "unsorted/tOfficerGroupSystem.h"
#include "unsorted/tIndividualShipSystemList.h"
#include "unsorted/tEngineeringOfficerSystem.h"
#include "unsorted/tScienceOfficerSystem.h"
#include "unsorted/tSecurityOfficerSystem.h"
#include "unsorted/tWeaponsOfficerSystem.h"
#include "unsorted/tHelmOfficerSystem.h"
#include "unsorted/tCommunicationsOfficerSystem.h"
#include "unsorted/tCaptainOfficerSystem.h"

// An entry is five ints, its kind the fourth, as in tEngineGroupSystem's constructor.
// FUNCTION: STARFLEETOP 0x0043a591
tOfficerGroupSystem::tOfficerGroupSystem(fn_owner_type* param_1, int param_2, int* param_3, int param_4)
{
    field_28 = param_2;
    field_2c = param_1;
    field_0c = 0x62;
    field_1c = 0x14;
    field_24 = new tIndividualShipSystemList;
    field_58 = 0;
    field_60 = 0;
    field_64 = 0;
    field_68 = 0;
    field_6c = 0;
    field_70 = 0;
    field_5c = 0;

    for (int i = 0; i < param_4; i++)
    {
        const tShipSystemEntry* entry = (const tShipSystemEntry*)&param_3[i * 5];
        switch (param_3[i * 5 + 3])
        {
        case 0x63:
            field_58 = new tEngineeringOfficerSystem(param_1, this, entry, 1);
            field_24->vfunction22(field_58);
            break;
        case 0x68:
            field_5c = new tScienceOfficerSystem(param_1, this, entry, 1);
            field_24->vfunction22(field_5c);
            break;
        case 0x64:
            field_60 = new tSecurityOfficerSystem(param_1, this, entry, 1);
            field_24->vfunction22(field_60);
            break;
        case 0x65:
            field_64 = new tWeaponsOfficerSystem(param_1, this, entry, 1);
            field_24->vfunction22(field_64);
            break;
        case 0x66:
            field_68 = new tHelmOfficerSystem(param_1, this, entry, 1);
            field_24->vfunction22(field_68);
            break;
        case 0x67:
            field_6c = new tCommunicationsOfficerSystem(param_1, this, entry, 1);
            field_24->vfunction22(field_6c);
            break;
        case 0x69:
            field_70 = new tCaptainOfficerSystem(param_1, this, entry, 1);
            field_24->vfunction22(field_70);
            break;
        }
    }

    field_50 = 0.0f;
    field_48 = 0.0;
}
