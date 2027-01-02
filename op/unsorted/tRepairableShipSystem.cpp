// Unit:      unsorted/tRepairableShipSystem.cpp
// Functions: 0x0043d3b3 to 0x0043d8b4, 14 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#define tvectormath_destructor
#include "Tiger/tvectormath.h"
#include "unsorted/tIndividualShipSystem.h"
#include "unsorted/tIndividualShipSystemList.h"
#include "unsorted/fn_0040ce21_type.h"

class tSFCStream;

// unsorted/fn_0040D63F.cpp: each saves or loads one field under a name.
void fn_0040e9df(long* value, tSFCStream& buf, unsigned char flags, char* name);
void fn_0040ea18(unsigned long* value, tSFCStream& buf, unsigned char flags, char* name);
void fn_0040eb35(float* value, tSFCStream& buf, unsigned char flags, char* name);
void fn_0040ec85(int size, void* value, tSFCStream& buf, unsigned char flags, char* name);

// HYPOTHESIS: a global tMatrix at 0x0090b1f0; its name is not known.
// FUNCTION: STARFLEETOP 0x0043d390
// FUNCTION: STARFLEETOP 0x0043d3a1
tMatrix g_0090b1f0;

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
            for (tRepairableShipSystem* p = (tRepairableShipSystem*)field_24->vfunction3(); p != 0;
                 p = (tRepairableShipSystem*)field_24->mGetNextListMember(p))
                total += p->vfunction86(0);
            return total;
        }
        if (field_10 < field_14)
            return (vfunction11() - vfunction9()) * field_78;
    }
    return 0;
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x0043d46c _$E7

// FUNCTION: STARFLEETOP 0x0043d46d
void tRepairableShipSystem::vfunction89()
{
    static fn_0040ce21_type marker("Which One?");
    if (vfunction46() == true)
    {
        int left = vfunction86(0);
        fn_0090be9c_type* g = g_0090be9c;
        left = left * (double)g->vfunction7() / (double)g->field_20;
        for (tRepairableShipSystem* p = (tRepairableShipSystem*)field_24->vfunction3(); p != 0;
             p = (tRepairableShipSystem*)field_24->mGetNextListMember(p))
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

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x0043d540 _$E9

// FUNCTION: STARFLEETOP 0x0043d541
float tRepairableShipSystem::vfunction90(float param_1, int param_2)
{
    static fn_0040ce21_type marker("This big?");
    field_60 += param_1;
    if (field_58 != 0)
    {
        // HYPOTHESIS: the system being repaired is a repairable one (slot 89 is called on it).
        tRepairableShipSystem* p = (tRepairableShipSystem*)vfunction44(field_58);
        if (p == 0)
            return vfunction95();
        float amount = field_60;
        field_60 = 0.0f;
        field_60 = p->vfunction90(amount, 1);
        if (field_60 > 0.0f)
        {
            if (field_5c & 6)
            {
                vfunction89();
                if (field_58 == 0)
                    return vfunction95();
            }
            else
                return vfunction95();
        }
    }
    else
    {
        if (vfunction46() == true)
            return vfunction95();
        int boxes = field_14 / 128;
        while (field_10 < field_74 && boxes * field_70 < field_60)
        {
            field_60 -= field_70;
            vfunction47(1);
        }
        if (field_10 >= field_74)
            return vfunction95();
    }
    return 0.0f;
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x0043d64a _$E11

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

// FUNCTION: STARFLEETOP 0x0043d722
void tRepairableShipSystem::vfunction91(unsigned int param_1, int param_2)
{
    static fn_0040ce21_type marker("Starting it now.");
    unsigned int mode = param_1;
    if (field_5c & 0x10)
        mode |= 0x10;
    field_5c = mode;
    if (param_2 != 0 && param_2 != field_20)
    {
        field_58 = param_2;
        // HYPOTHESIS: the systems slots 43 and 40 give are repairable ones (slots 90 and 98 are
        // called on them).
        tRepairableShipSystem* p = (tRepairableShipSystem*)vfunction44(param_2);
        if (p == 0)
        {
            vfunction95();
            return;
        }
        p->vfunction91(param_1, 0);
        for (p = (tRepairableShipSystem*)p->vfunction41(); p != this; p = (tRepairableShipSystem*)p->vfunction41())
        {
            p->vfunction99(param_1, param_2);
            p->vfunction16();
        }
        while (p != 0)
        {
            p->vfunction99(8, param_2);
            p->vfunction16();
            p = (tRepairableShipSystem*)p->vfunction41();
        }
    }
    else if (vfunction46() == true)
    {
        if (field_58 == 0)
            vfunction89();
        if (field_58 == 0)
        {
            vfunction95();
            return;
        }
        tRepairableShipSystem* p = (tRepairableShipSystem*)vfunction44(field_58);
        if (p == 0)
        {
            vfunction95();
            return;
        }
        p->vfunction91(param_1, 0);
        for (p = (tRepairableShipSystem*)vfunction41(); p != 0; p = (tRepairableShipSystem*)p->vfunction41())
        {
            int id = vfunction16();
            p->vfunction99(8, id);
        }
    }
    else
    {
        if (field_5c & 1)
        {
            field_74 = (field_10 + 0x80) & ~0x7f;
            if (field_74 > field_14)
                field_74 = field_14;
        }
        if (field_5c & 2)
            field_74 = field_14;
        if (field_5c & 4)
            field_74 = field_14;
        if (!(field_5c & 1) && !(field_5c & 2) && !(field_5c & 4))
            field_74 = 0;
    }
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x0043d8b3 _$E13

// FUNCTION: STARFLEETOP 0x0043d8b4
// HYPOTHESIS: the first argument is the stream, passed to this class as an int; the field
// names are the strings the original passes.
unsigned tRepairableShipSystem::mStreamOutSystemSpecificData(tSFCStream &s, unsigned int param_2, unsigned int param_3)
{
    if ((param_2 & 0x08) > 0)
    {
        param_2 = vfunction24((int)&s, param_2, param_3);
        fn_0040ea18((unsigned long*)&field_58, s, param_3, "fSubSystemToRepairID");
        fn_0040eb35(&field_70, s, param_3, "fStandardRepairCostPerHealth");
        fn_0040eb35(&field_60, s, param_3, "fExcessRepair");
        fn_0040e9df((long*)&field_6c, s, param_3, "fStandardRepairCostPerBox");
        fn_0040e9df((long*)&field_74, s, param_3, "fRepairToThisHealth");
        fn_0040e9df((long*)&field_78, s, param_3, "fHowImportantAmIToRepair");
        fn_0040ec85(4, &field_5c, s, param_3, "fRepairMode");
    }
    else if ((param_2 & 0x20) > 0)
    {
    }
    else if ((param_2 & 0x80) > 0)
    {
        param_2 = vfunction24((int)&s, param_2, param_3);
        fn_0040ea18((unsigned long*)&field_58, s, param_3, "fSubSystemToRepairID");
        fn_0040eb35(&field_70, s, param_3, "fStandardRepairCostPerHealth");
        fn_0040eb35(&field_60, s, param_3, "fExcessRepair");
        fn_0040e9df((long*)&field_6c, s, param_3, "fStandardRepairCostPerBox");
        fn_0040e9df((long*)&field_74, s, param_3, "fRepairToThisHealth");
        fn_0040e9df((long*)&field_78, s, param_3, "fHowImportantAmIToRepair");
        fn_0040ec85(4, &field_5c, s, param_3, "fRepairMode");
    }
    return param_2;
}
