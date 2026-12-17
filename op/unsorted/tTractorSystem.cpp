//	tTractorSystem.cpp
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)

#include "unsorted/tEntityShip.h"
#include "unsorted/tEntityAsteroid.h"

// The exe's double at 0x00799728, also added by tRepairableShipSystem::vfunction95.
extern double g_00799728;

// FUNCTION: STARFLEETOP 0x004543e9
float tTractorSystem::vfunction95()
{
    float result = field_60 + g_00799728;
    field_60 = 0.0f;
    field_74 = 0;
    field_58 = 0;
    field_5c = 0;
    return result;
}

// FUNCTION: STARFLEETOP 0x004545cb
int tEntityAsteroid::vfunction18()
{
    return 3;
}

// FUNCTION: STARFLEETOP 0x004545cf
// FUNCTION: STARFLEETOP 0x004545eb
tTractorSystem::~tTractorSystem()
{
    vfunction63();
    field_108 = 0.0f;
    fn_004552cf(1);
    if (field_13c)
    {
        g_0084b47c->vfunction14(field_13c, fn_0045371c());
        field_13c = 0;
    }
}

// FUNCTION: STARFLEETOP 0x004546d8
void tTractorSystem::vfunction62()
{
    field_45 = true;
    fn_00454851();
}

// FUNCTION: STARFLEETOP 0x004546e1
void tTractorSystem::fn_004546e1()
{
    field_144 = -1;
    field_148 = -1;
}

// FUNCTION: STARFLEETOP 0x004547a9
void tTractorSystem::vfunction63()
{
    if (field_128 == 1)
    {
        fn_00454eca();
        field_128 = 0;
        if (field_13c)
        {
            // HYPOTHESIS: the original calls vftable slot 36 virtually here; the header's
            // four-argument signature for that slot does not allow the call.
            g_0084b47c->vfunction14(field_13c, fn_0045371c());
            field_13c = 0;
        }
    }
    field_124 = -1;
    field_45 = 0;
}

// FUNCTION: STARFLEETOP 0x00454803
void tTractorSystem::fn_00454803(int param_1)
{
    if (((tEntityShip *)vfunction33())->vfunction32() && param_1 == 0)
    {
        return;
    }
    if (param_1 != field_138)
    {
        bool flag = field_45;
        vfunction63();
        if (flag)
        {
            field_45 = true;
            field_3c = 0;
        }
    }
    field_138 = param_1;
}
