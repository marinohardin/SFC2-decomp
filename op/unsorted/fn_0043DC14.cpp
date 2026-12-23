// Unit:      unsorted/fn_0043DC14.cpp
// Functions: 0x0043dc14 to 0x0043dfb3, 2 in op/UNITS.tsv
// Profile:   game-release (harness/units.json)

#include "unsorted/tSensorGroupSystem.h"
#include "unsorted/tIndividualShipSystemList.h"
#include "unsorted/tSensorSystem.h"
#include "unsorted/tSpecialSensorSystem.h"

// FUNCTION: STARFLEETOP 0x0043dc14
tSensorGroupSystem::tSensorGroupSystem(fn_owner_type* param_1, int param_2, int* param_3, int param_4)
    : field_168(0.0f), field_16c(0.0f), field_170(0.0f), field_174(0.0f), field_178(0.0f),
      field_17c(0.0f), field_180(0.0f), field_184(0), field_188(0)
{
    field_28 = param_2;
    field_2c = param_1;
    field_0c = 0x59;
    field_78 = 0x32;
    field_1c = 0x14;
    tIndividualShipSystem* system = this;
    system->vfunction49(0x300 - field_14);
    int level = 0x300 - field_10;
    system->vfunction47(level);
    field_24 = new tIndividualShipSystemList;
    field_80 = 0;
    field_84 = 0;
    field_88 = 0;

    for (int i = 0; i < param_4; i++)
    {
        int* entry = &param_3[i * 5];
        tRepairableShipSystem* part;
        switch (entry[3])
        {
        case 0x5a:
            part = new tSensorSystem(param_1, (int)this, entry, 1);
            field_80 = (fn_0043e366_part*)part;
            break;
        case 0x5b:
            part = new tScannerSystem(param_1, (int)this, entry, 1);
            field_84 = (fn_0043e366_part*)part;
            break;
        case 0x5c:
            part = new tSpecialSensorSystem((int)param_1, (int)this, entry, 1);
            field_88 = (fn_0043e366_part*)part;
            break;
        default:
            continue;
        }
        field_24->vfunction22(part);
    }

    field_d4.vfunction2(0);
    field_d4.vfunction2(0);
    field_d4.vfunction4(0);
    field_d4.vfunction3(6);
    field_f8.vfunction4(0);
    field_f8.vfunction3(6);
    field_8c.vfunction5(0.0f);
    field_8c.vfunction4(6.0f);
    field_b0.vfunction5(0.0f);
    field_b0.vfunction4(6.0f);
    field_f8.vfunction2(0);
    field_8c.vfunction3(0.0f);
    field_b0.vfunction3(0.0f);
    field_11c.vfunction5(-15.0f);
    field_11c.vfunction4(15.0f);
    field_140.vfunction5(-15.0f);
    field_140.vfunction4(15.0f);
    field_11c.vfunction3(0.0f);
    field_140.vfunction3(0.0f);

    field_1d8 = 0;
    field_1d9 = 0;
    field_190 = 1.0 / (field_14 >> 1);
    field_198 = 0.0;
    field_1dc = 0.0f;
    for (int j = 0; j < 12; j++)
        field_1e0[j] = -1;
}

// FUNCTION: STARFLEETOP 0x0043dfb3
tMinMaxInt::tMinMaxInt()
{
    m1c = 1;
    m20 = 0;
    m18 = 0;
}
