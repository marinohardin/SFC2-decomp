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

// FUNCTION: STARFLEETOP 0x0044f98f
bool tShuttleBaySystem::fn_0044f98f(int param_1)
{
    int count = field_108[param_1];
    field_138[param_1] = count;
    fn_0044f559(param_1, count, field_2c8[param_1]);
    field_108[param_1] = 0;
    tEntityShip* ship = (tEntityShip*)field_2c->vfunction108();
    if (ship)
        ship->vfunction61();
    if (vfunction35())
        g_0084b47c->vfunction7(0x3f, -1);
    return true;
}

// FUNCTION: STARFLEETOP 0x0044f9fc
bool tShuttleBaySystem::fn_0044f9fc(int param_1)
{
    field_248[param_1] = field_148[param_1];
    fn_0044f559(param_1, 1, 0);
    field_148[param_1] = 0;
    if (vfunction35())
        g_0084b47c->vfunction7(0x3d, -1);
    return true;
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
