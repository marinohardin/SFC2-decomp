//	fn_0044F93C.cpp: functions of the 4 KB page from 0x0044f93c; original file unknown.
// Evidence:  page (functions with no unit or class evidence)

#include "unsorted/tShuttleBaySystem.h"
#include "unsorted/tEntityShip.h"

// FUNCTION: STARFLEETOP 0x0044f93c
bool tShuttleBaySystem::fn_0044f93c()
{
    tEntityShip* ship = (tEntityShip*)field_2c->vfunction108();
    bool result = false;
    if (fn_0045022a() && ship->vfunction32() != true)
    {
        for (int i = 0; i < 4; i++)
        {
            if (field_108[i] > 0)
            {
                fn_0044f98f(i);
                result = true;
            }
        }
    }
    return result;
}

// FUNCTION: STARFLEETOP 0x0044fa4c
int tShuttleBaySystem::fn_0044fa4c()
{
    int total = 0;
    for (int i = 0; i < 32; i++)
    {
        if (field_248[i] > 0)
            total += field_248[i];
    }
    return total;
}

// FUNCTION: STARFLEETOP 0x0044fad7
void tShuttleBaySystem::fn_0044fad7(int param_1)
{
    field_318[param_1] = -1;
}

// FUNCTION: STARFLEETOP 0x0044fae6
void tShuttleBaySystem::fn_0044fae6(int param_1)
{
    field_318[param_1] = field_3a8[param_1];
}

// FUNCTION: STARFLEETOP 0x0044fafb
void tShuttleBaySystem::fn_0044fafb(int param_1)
{
    field_328[param_1] = -1;
}

// FUNCTION: STARFLEETOP 0x0044fb0a
void tShuttleBaySystem::fn_0044fb0a(int param_1)
{
    field_328[param_1] = field_1c8[param_1];
}
