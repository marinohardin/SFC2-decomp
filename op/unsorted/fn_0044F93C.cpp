//	fn_0044F93C.cpp: functions of the 4 KB page from 0x0044f93c; original file unknown.
// Evidence:  page (functions with no unit or class evidence)

#include "unsorted/tShuttleBaySystem.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/fn_00510a85_object.h"
#include "unsorted/fn_0090bed4_Object.h"
#include "unsorted/tAIHelmOfficer.h"
#include "unsorted/tCommandCombatStyleKill.h"
#include "unsorted/tCommandHelmDefendEntity.h"
#include "unsorted/tCommandTacticOverrun.h"
#include "unsorted/tCommandTacticSnipe.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/fn_00450af3_tree.h"	// MATCH-ONLY: the claimed assignment of the notifiees' set

extern tEntityMgr g_008e1060;
extern float g_007962f8;	// 10.0f
extern float g_0079e0cc;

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

// HYPOTHESIS: the slot, next to 0x0044fac1's (vfunction121) in the vftable; queues a voice
// message by the state.
// FUNCTION: STARFLEETOP 0x0044fa68
void tShuttleBaySystem::vfunction120(int param_1, int param_2)
{
    fn_0044fb1f(param_1, param_2);
    if (vfunction35())
    {
        int message = -1;
        switch (param_2)
        {
        case 0:
            message = 0x12;
            break;
        case 1:
            message = 0x14;
            break;
        case 2:
            message = 0x15;
            break;
        case 3:
            message = 0x13;
            break;
        case 4:
            message = 0x16;
            break;
        }
        g_p0096d5d8->fn_00510a85(message);
    }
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

// Orders the shuttle in entry param_1 of field_3a8 by the state: 0 overruns the target of the
// player's ship, 1 defends that target, 2 defends the player's ship, 3 snipes at the target and
// 4 disengages.
// FUNCTION: STARFLEETOP 0x0044fb1f
void tShuttleBaySystem::fn_0044fb1f(int param_1, int param_2)
{
    int shuttle = field_3a8[param_1];
    int player = ((tObject_00525081*)&g_008e1060)->fn_00525081();
    tEntity* ship = (tEntity*)g_008e1060.fn_0042496f(player);
    if (ship)
    {
        int target = ship->vfunction12();
        switch (param_2)
        {
        case 0:
        {
            tCommandTacticOverrun tactic(target, 10);
            tCommandCombatStyleKill style(10);
            g_p0090bed4->fn_00522bdf(shuttle, (tCommandDestination*)&tactic);
            g_p0090bed4->fn_00522bdf(shuttle, (tCommandDestination*)&style);
            fn_0044fad7(param_1);
            break;
        }
        case 3:
        {
            tCommandTacticSnipe tactic(target, 10);
            tCommandCombatStyleKill style(10);
            g_p0090bed4->fn_00522bdf(shuttle, (tCommandDestination*)&tactic);
            g_p0090bed4->fn_00522bdf(shuttle, (tCommandDestination*)&style);
            fn_0044fad7(param_1);
            break;
        }
        case 1:
        {
            tCommandHelmDefendEntity command(10, target, g_007962f8, g_0079e0cc);
            g_p0090bed4->fn_00522bdf(shuttle, (tCommandDestination*)&command);
            fn_0044fad7(param_1);
            break;
        }
        case 2:
        {
            tCommandHelmDefendEntity command(10, player, g_007962f8, g_0079e0cc);
            g_p0090bed4->fn_00522bdf(shuttle, (tCommandDestination*)&command);
            fn_0044fad7(param_1);
            break;
        }
        case 4:
        {
            tCommandDisengage command(0, 10);
            g_p0090bed4->fn_00522bdf(shuttle, (tCommandDestination*)&command);
            fn_0044fae6(param_1);
            break;
        }
        }
    }
}

// As 0x0044fb1f, for the entries of field_1c8.
// FUNCTION: STARFLEETOP 0x0044fd2b
void tShuttleBaySystem::fn_0044fd2b(int param_1, int param_2)
{
    int shuttle = field_1c8[param_1];
    int player = ((tObject_00525081*)&g_008e1060)->fn_00525081();
    tEntity* ship = (tEntity*)g_008e1060.fn_0042496f(player);
    if (ship)
    {
        int target = ship->vfunction12();
        switch (param_2)
        {
        case 0:
        {
            tCommandTacticOverrun tactic(target, 10);
            tCommandCombatStyleKill style(10);
            g_p0090bed4->fn_00522bdf(shuttle, (tCommandDestination*)&tactic);
            g_p0090bed4->fn_00522bdf(shuttle, (tCommandDestination*)&style);
            fn_0044fafb(param_1);
            break;
        }
        case 3:
        {
            tCommandTacticSnipe tactic(target, 10);
            tCommandCombatStyleKill style(10);
            g_p0090bed4->fn_00522bdf(shuttle, (tCommandDestination*)&tactic);
            g_p0090bed4->fn_00522bdf(shuttle, (tCommandDestination*)&style);
            fn_0044fafb(param_1);
            break;
        }
        case 1:
        {
            tCommandHelmDefendEntity command(10, target, g_007962f8, g_0079e0cc);
            g_p0090bed4->fn_00522bdf(shuttle, (tCommandDestination*)&command);
            fn_0044fafb(param_1);
            break;
        }
        case 2:
        {
            tCommandHelmDefendEntity command(10, player, g_007962f8, g_0079e0cc);
            g_p0090bed4->fn_00522bdf(shuttle, (tCommandDestination*)&command);
            fn_0044fafb(param_1);
            break;
        }
        case 4:
        {
            tCommandDisengage command(0, 10);
            g_p0090bed4->fn_00522bdf(shuttle, (tCommandDestination*)&command);
            fn_0044fb0a(param_1);
            break;
        }
        }
    }
}

// HYPOTHESIS: puts the four timers in order: a later one that is ahead of the one before it trades
// places with it.
// FUNCTION: STARFLEETOP 0x0044ff32
void tShuttleBaySystem::fn_0044ff32()
{
    if (field_424 > field_400)
    {
        float value = field_400;
        field_400 = field_424;
        field_424.vfunction3(value);
    }
    if (field_400 > field_3dc)
    {
        float value = field_3dc;
        field_3dc = field_400;
        field_400.vfunction3(value);
    }
    if (field_3dc > field_3b8)
    {
        float value = field_3b8;
        field_3b8 = field_3dc;
        field_3dc.vfunction3(value);
    }
}

// The implicit assignment of tMinMaxFloat.
// FUNCTION: STARFLEETOP 0x0044fff4 ??4tMinMaxFloat@@QAEAAV0@ABV0@@Z
