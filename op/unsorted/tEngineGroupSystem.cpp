//	tEngineGroupSystem.cpp: tEngineGroupSystem, the group of the ship's engines.
// Unit:      unsorted/tEngineGroupSystem.cpp
// Functions: 0x0043933f to 0x00439a0b, 12 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tEngineGroupSystem.h"
#include "unsorted/tShipSystems.h"
#include "unsorted/tValueBase.h"

// HYPOTHESIS: a double global at 0x0090bef0, another clock.
extern double g_0090bef0;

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
