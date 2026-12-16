// Unit:      unsorted/tRepairableShipSystem.cpp
// Functions: 0x0043d3b3 to 0x0043d8b4, 14 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tIndividualShipSystem.h"
#include "unsorted/tIndividualShipSystemList.h"
#include "unsorted/fn_0040ce21_type.h"

class tSFCStream;

// unsorted/fn_0040D63F.cpp: each saves or loads one field under a name.
void fn_0040e9df(long* value, tSFCStream& buf, unsigned char flags, char* name);
void fn_0040ea18(unsigned long* value, tSFCStream& buf, unsigned char flags, char* name);
void fn_0040eb35(float* value, tSFCStream& buf, unsigned char flags, char* name);
void fn_0040ec85(int size, void* value, tSFCStream& buf, unsigned char flags, char* name);

// FUNCTION: STARFLEETOP 0x0043d3b3
int tRepairableShipSystem::vfunction86(int param_1)
{
    static fn_0040ce21_type marker("Fix it NOW!!");
    if (param_1 != 0)
    {
        tRepairableShipSystem* p = (tRepairableShipSystem*)vfunction44(param_1);
        if (p != 0)
            return p->vfunction86(0);
    }
    else
    {
        if (vfunction46() == true)
        {
            int total = 0;
            // HYPOTHESIS: the members of a group are repairable systems (slot 85 is called on each).
            for (tRepairableShipSystem* p = (tRepairableShipSystem*)field_24->vfunction2(); p != 0;
                 p = (tRepairableShipSystem*)field_24->vfunction5(p))
                total += p->vfunction86(0);
            return total;
        }
        if (field_10 < field_14)
            return (vfunction11() - vfunction9()) * field_78;
    }
    return 0;
}

// FUNCTION: STARFLEETOP 0x0043d46d
void tRepairableShipSystem::vfunction89()
{
    static fn_0040ce21_type marker("Which One?");
    if (vfunction46() == true)
    {
        int left = vfunction86(0);
        fn_0090be9c_type* g = g_0090be9c;
        left = left * (double)g->vfunction7() / (double)g->field_20;
        for (tRepairableShipSystem* p = (tRepairableShipSystem*)field_24->vfunction2(); p != 0;
             p = (tRepairableShipSystem*)field_24->vfunction5(p))
        {
            left -= p->vfunction86(0);
            if (left < 0)
            {
                field_58 = p->vfunction16();
                p->vfunction89();
                return;
            }
        }
        field_58 = 0;
    }
    else
        field_58 = 0;
}

// FUNCTION: STARFLEETOP 0x0043d64b
void tRepairableShipSystem::vfunction88()
{
    field_5c |= 0x10;
    field_68 = 0.25f;
}

// FUNCTION: STARFLEETOP 0x0043d657
void tRepairableShipSystem::vfunction51()
{
    vfunction88();
    tIndividualShipSystem::vfunction51();
}

// FUNCTION: STARFLEETOP 0x0043d670
void tRepairableShipSystem::vfunction53(int param_1)
{
    vfunction88();
    tIndividualShipSystem::vfunction53(param_1);
}

// FUNCTION: STARFLEETOP 0x0043d696
void tRepairableShipSystem::vfunction39(float param_1)
{
    if (field_68 > 0.0f)
    {
        if (field_5c & 0x10)
        {
            if (g_0090be9c->fn_004105b4() > field_68 * 4.0f)
                field_5c &= ~0x10;
        }
        else
        {
            if (g_0090be9c->fn_004105b4() < field_68 * 4.0f)
                field_5c |= 0x10;
        }
        field_68 -= param_1;
        if (field_68 <= 0.0f)
        {
            field_5c &= ~0x10;
            field_68 = 0.0f;
        }
    }
}

// FUNCTION: STARFLEETOP 0x0043d709
int tRepairableShipSystem::vfunction9()
{
    return field_10 >> 7;
}

// FUNCTION: STARFLEETOP 0x0043d710
int tRepairableShipSystem::vfunction10()
{
    return vfunction85();
}

// FUNCTION: STARFLEETOP 0x0043d718
int tRepairableShipSystem::vfunction85()
{
    return (field_10 + 0x40) >> 7;
}

// FUNCTION: STARFLEETOP 0x0043d8b4
// HYPOTHESIS: the first argument is the stream, passed to this class as an int; the field
// names are the strings the original passes.
unsigned int tRepairableShipSystem::vfunction23(int param_1, unsigned int param_2, int param_3)
{
    if ((param_2 & 0x08) > 0)
    {
        param_2 = vfunction24(param_1, param_2, param_3);
        fn_0040ea18((unsigned long*)&field_58, *(tSFCStream*)param_1, param_3, "fSubSystemToRepairID");
        fn_0040eb35(&field_70, *(tSFCStream*)param_1, param_3, "fStandardRepairCostPerHealth");
        fn_0040eb35(&field_60, *(tSFCStream*)param_1, param_3, "fExcessRepair");
        fn_0040e9df((long*)&field_6c, *(tSFCStream*)param_1, param_3, "fStandardRepairCostPerBox");
        fn_0040e9df((long*)&field_74, *(tSFCStream*)param_1, param_3, "fRepairToThisHealth");
        fn_0040e9df((long*)&field_78, *(tSFCStream*)param_1, param_3, "fHowImportantAmIToRepair");
        fn_0040ec85(4, &field_5c, *(tSFCStream*)param_1, param_3, "fRepairMode");
    }
    else if ((param_2 & 0x20) > 0)
    {
    }
    else if ((param_2 & 0x80) > 0)
    {
        param_2 = vfunction24(param_1, param_2, param_3);
        fn_0040ea18((unsigned long*)&field_58, *(tSFCStream*)param_1, param_3, "fSubSystemToRepairID");
        fn_0040eb35(&field_70, *(tSFCStream*)param_1, param_3, "fStandardRepairCostPerHealth");
        fn_0040eb35(&field_60, *(tSFCStream*)param_1, param_3, "fExcessRepair");
        fn_0040e9df((long*)&field_6c, *(tSFCStream*)param_1, param_3, "fStandardRepairCostPerBox");
        fn_0040e9df((long*)&field_74, *(tSFCStream*)param_1, param_3, "fRepairToThisHealth");
        fn_0040e9df((long*)&field_78, *(tSFCStream*)param_1, param_3, "fHowImportantAmIToRepair");
        fn_0040ec85(4, &field_5c, *(tSFCStream*)param_1, param_3, "fRepairMode");
    }
    return param_2;
}
