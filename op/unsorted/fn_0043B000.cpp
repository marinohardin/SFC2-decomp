// Unit:      unsorted/fn_0043B000.cpp
// Functions: 0x0043b0b6 to 0x0043b326, 6 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tCommunicationsOfficerSystem.h"

// FUNCTION: STARFLEETOP 0x0043b23e
void tCommunicationsOfficerSystem::fn_0043b23e()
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
