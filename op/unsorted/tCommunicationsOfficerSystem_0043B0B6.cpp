// Unit:      unsorted/tCommunicationsOfficerSystem_0043B0B6.cpp
// Functions: 0x0043b0b6 to 0x0043b326, 6 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tCommunicationsOfficerSystem.h"
#include "unsorted/tEntity.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tObject_0096ed60.h"

extern tEntityMgr g_008e1060;

// FUNCTION: STARFLEETOP 0x0043b0b6
void tCommunicationsOfficerSystem::fn_0043b0b6(long param_1, long param_2, long param_3, const tString &param_4)
{
    fn_0043acb4_Object *entry = fn_0043af72(param_2);
    if (entry)
    {
        if (param_1 < 0)
        {
            int unused = -1;
            for (int i = 0; i < 2; i++)
            {
                if (entry->field_5c & (i + 1))
                {
                    if (entry->field_54[i] == param_3)
                        return;
                }
                else if (unused == -1)
                    unused = i;
            }
            if (unused >= 0)
                param_1 = unused;
            if (param_1 < 0)
                return;
        }
        if (param_1 < 2)
        {
            entry->field_04[param_1] = param_4;
            entry->field_54[param_1] = param_3;
            entry->field_5c |= param_1 + 1;
            if (param_2 == field_1a8)
                fn_0043afb6(param_2);
        }
    }
}

// FUNCTION: STARFLEETOP 0x0043b14b
void tCommunicationsOfficerSystem::fn_0043b14b(long param_1)
{
    fn_0043acb4_Object *entry = fn_0043af3f(param_1);
    if (entry)
    {
        entry->field_5c = 0;
        if (entry->field_00 == field_1a8)
            fn_0043afb6(param_1);
        entry->field_00 = -1;
    }
}

// FUNCTION: STARFLEETOP 0x0043b17f
void tCommunicationsOfficerSystem::fn_0043b17f(long param_1, long param_2, long param_3)
{
    fn_0043acb4_Object *entry = fn_0043af3f(param_2);
    if (entry)
    {
        if (param_3 >= 0)
        {
            for (int i = 0; i < 2; i++)
            {
                if (entry->field_54[i] == param_3)
                    param_1 = i;
            }
        }
        param_1++;
        if (param_1 >= 1 && param_1 <= 2)
        {
            entry->field_5c &= ~param_1;
            if (param_2 == field_1a8)
                fn_0043afb6(param_2);
            if (!entry->field_5c)
                entry->field_00 = -1;
        }
    }
}

// FUNCTION: STARFLEETOP 0x0043b1eb
void tCommunicationsOfficerSystem::dc_SetMessageFilter(char param_1, char param_2, char param_3, char param_4)	// the text below shows only the kinds whose flag is set
{
    field_18c[0] = param_1;
    field_18c[1] = param_2;
    field_18c[2] = param_3;
    field_18c[3] = param_4;
    if (!param_1 && !param_2 && !param_3 && !param_4)
        field_18c[4] = true;
    else
        field_18c[4] = false;
    dc_UpdateMessageText();
}

// FUNCTION: STARFLEETOP 0x0043b23e
void tCommunicationsOfficerSystem::dc_UpdateMessageText()
{
    int count = 0;
    int i;

    for (i = 0; i < 5; i++)
    {
        if (field_18c[i])
            count++;
    }

    tString text("");
    if (count != 0)
    {
        int first = 0;
        int lines = 0;
        fn_0043ace5_Object *message;
        for (i = field_c0; i > 0 && lines < 18; i--)
        {
            message = field_b0[i - 1];
            if (message && field_18c[message->field_00])
            {
                lines++;
                first = i - 1;
            }
        }
        for (; first < field_c0; first++)
        {
            message = field_b0[first];
            if (message && field_18c[message->field_00])
            {
                text += "...";
                text += message->field_04;
            }
        }
    }
    field_c4 = text;
}

// FUNCTION: STARFLEETOP 0x0043b326
void tCommunicationsOfficerSystem::fn_0043b326(int param_1)
{
    fn_0043acb4_Object *entry = fn_0043af3f(field_1a8);
    if (field_188 == 2)
        param_1 = 1;
    if (entry)
    {
        tEntity *entity = (tEntity *)g_008e1060.fn_0042496f(field_1a8);
        tEntity *player = g_008e1060.mGetPlayersControledEntity();
        if (entity)
            gObject_0096ed60.fn_0052c7cc((int32)0x40, entry->field_54[param_1], field_1a8, entity->fTeam,
                player->fTeam, (int32)0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    }
}
