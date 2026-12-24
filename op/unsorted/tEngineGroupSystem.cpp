//	tEngineGroupSystem.cpp: tEngineGroupSystem, the group of the ship's engines.
// Unit:      unsorted/tEngineGroupSystem.cpp
// Functions: 0x0043933f to 0x00439a0b, 12 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tEngineGroupSystem.h"
#include "unsorted/tIndividualShipSystemList.h"
#include "unsorted/tShipSystems.h"
#include "unsorted/tValueBase.h"

// HYPOTHESIS: a double global at 0x0090bef0, another clock.
extern double g_0090bef0;

// FUNCTION: STARFLEETOP 0x0043933f
tEngineGroupSystem::tEngineGroupSystem(fn_owner_type* param_1, int param_2, int* param_3, int param_4)
{
    field_28 = param_2;
    field_2c = param_1;
    field_0c = 0x48;
    field_1c = 0x14;
    field_24 = new tIndividualShipSystemList;
    field_58 = 0;
    field_5c = 0;
    field_60 = 0;
    field_64 = 0;
    field_68 = 0;
    field_78 = false;

    for (int i = 0; i < param_4; i++)
    {
        int* entry = &param_3[i * 5];
        tRepairableShipSystem* engine;
        switch (entry[3])
        {
        case 0x49: engine = field_58 = new tWarpEngine(param_1, this, entry, 1); break;
        case 0x4a: engine = field_5c = new tWarpEngine(param_1, this, entry, 1); break;
        case 0x4b: engine = field_60 = new tWarpEngine(param_1, this, entry, 1); break;
        case 0x4c: engine = field_64 = new tImpulseEngine(param_1, this, entry, 1); break;
        case 0x4d: engine = field_68 = new tAPRSystem(param_1, this, entry, 1); break;
        default: continue;
        }
        field_24->vfunction22(engine);
    }

    if (field_2c)
        ((tShipSystems*)field_2c)->vfunction141((int)vfunction86());

    field_79 = false;
    field_50 = 0.0f;
    field_48 = 0.0;
}

// FUNCTION: STARFLEETOP 0x0043952e
// FUNCTION: STARFLEETOP 0x0043954a
tEngineGroupSystem::~tEngineGroupSystem()
{
}

// FUNCTION: STARFLEETOP 0x00439555
tRepairableShipSystem* tEngineGroupSystem::fn_00439555(int param_1)
{
    switch (param_1)
    {
    default: return 0;
    case 4: return field_64;
    case 3: return field_68;
    case 2: return field_60;
    case 1: return field_5c;
    case 0: return field_58;
    }
}

// FUNCTION: STARFLEETOP 0x00439588
int tEngineGroupSystem::vfunction17()
{
    float warp = field_58 ? field_58->vfunction17() : 0;
    warp += field_5c ? field_5c->vfunction17() : 0;
    warp += field_60 ? field_60->vfunction17() : 0;

    int other = (int)warp;
    other += field_64 ? field_64->vfunction17() : 0;
    other += field_68 ? field_68->vfunction17() : 0;

    return (int)(other / 3 + warp * 0.1f);
}

// FUNCTION: STARFLEETOP 0x00439633
void tEngineGroupSystem::vfunction39(float param_1)
{
    field_50 += param_1;

    double now = g_00c7c148;
    if (now - field_48 >= 100000.0)
    {
        fn_0090be9c_type* timer = g_0090be9c;
        field_48 = (double)timer->vfunction7() / timer->field_20 * 100000.0 + now;
        field_50 = 0.0f;

        if (!field_79)
        {
            field_79 = true;
            ((tShipSystems*)field_2c)->vfunction141((int)vfunction86());
        }

        tValue<float>* value = ((tShipSystems*)field_2c)->vfunction42();
        // HYPOTHESIS: a double; the original loads the float value and compares it on the stack.
        double power = vfunction86();
        if (value->m18 != power)
            ((tShipSystems*)field_2c)->vfunction16();

        if (field_78 && g_0090bef0 > field_70)
        {
            fn_004397ec();
            field_70 += 0.5;
        }
    }
}

// FUNCTION: STARFLEETOP 0x00439718
void tEngineGroupSystem::fn_00439718()
{
    if (!field_78)
    {
        field_78 = true;
        field_70 = g_0090bef0 + 0.5;
        ((tShipSystems*)field_2c)->vfunction141((int)vfunction86());
        ((tShipSystems*)field_2c)->vfunction16();

        vfunction33_result* owner = vfunction33();
        g_0084b47c->vfunction7(0x92, owner->field_1c);
    }
}

// FUNCTION: STARFLEETOP 0x00439779
void tEngineGroupSystem::fn_00439779()
{
    if (field_78)
    {
        field_78 = false;
        double now = g_0090bef0;
        if (0.5 - (field_70 - now) > 0.03f)
            fn_004397ec();
        ((tShipSystems*)field_2c)->vfunction141((int)vfunction86());
        ((tShipSystems*)field_2c)->vfunction16();

        vfunction33_result* owner = vfunction33();
        g_0084b47c->vfunction7(0x93, owner->field_1c);
    }
}

// FUNCTION: STARFLEETOP 0x004397ec
void tEngineGroupSystem::fn_004397ec()
{
    int first = 0;
    int second = 0;
    int third = 0;
    if (field_58)
        first = field_58->vfunction10();
    if (field_5c)
        second = field_5c->vfunction10();
    if (field_60)
        third = field_60->vfunction10();

    if (vfunction33()->field_944 >= 4)
    {
        if (first > 0 || second > 0)
        {
            if (first > second)
                field_58->vfunction53(1);
            else
                field_5c->vfunction53(1);
        }
        else if (third > 0)
        {
            field_60->vfunction53(1);
        }
    }
    else
    {
        if (first > 0)
            field_58->vfunction53(1);
        if (second > 0)
            field_5c->vfunction53(1);
        if (third > 0)
            field_60->vfunction53(1);
    }

    ((tShipSystems*)field_2c)->vfunction141((int)vfunction86());
    ((tShipSystems*)field_2c)->vfunction16();

    if (vfunction35())
    {
        vfunction33_result* owner = vfunction33();
        g_0084b47c->vfunction7(0x4d, owner->field_1c);
    }
}

// FUNCTION: STARFLEETOP 0x004398d1
float tEngineGroupSystem::vfunction85()
{
    float total = 0.0f;
    float scale = 1.0f;
    if (field_78)
        scale = 2.0f;

    if (field_58)
        total = field_58->vfunction10() * scale;
    if (field_5c)
        total += field_5c->vfunction10() * scale;
    if (field_60)
        total += field_60->vfunction10() * scale;
    if (field_64)
        total += field_64->vfunction10();
    if (field_68)
        total += field_68->vfunction10();

    if (total < 0.0f)
        total = 0.0f;
    return total;
}

// FUNCTION: STARFLEETOP 0x00439988
float tEngineGroupSystem::vfunction87()
{
    float total = 0.0f;
    float scale = 1.0f;
    if (field_78)
        scale = 2.0f;

    if (field_58)
        total = field_58->vfunction10() * scale;
    if (field_5c)
        total += field_5c->vfunction10() * scale;
    if (field_60)
        total += field_60->vfunction10() * scale;

    if (total < 0.0f)
        total = 0.0f;
    return total;
}

// FUNCTION: STARFLEETOP 0x00439a0b
float tEngineGroupSystem::vfunction86()
{
    float total = 0.0f;
    float scale = 1.0f;
    if (field_78)
        scale = 2.0f;

    if (field_58)
        total = field_58->vfunction11() * scale;
    if (field_5c)
        total += field_5c->vfunction11() * scale;
    if (field_60)
        total += field_60->vfunction11() * scale;
    if (field_64)
        total += field_64->vfunction11();
    if (field_68)
        total += field_68->vfunction11();

    if (total < 0.0f)
        total = 0.0f;
    return total;
}
