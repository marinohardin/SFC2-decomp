// fn_0044B000.cpp: the functions of the page at 0x0044b000 (original file unknown).

#include "unsorted/tShipSystemsExt.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tIndividualShipSystem.h"
#include "Source/entity/entity_physical.h"
#include "unsorted/fn_004a9803_Object.h"
#include <stdio.h>

int fn_00454339(short);
float frand();
int __fastcall fn_004b94dc(void *self);

// HYPOTHESIS: a factor picked by the ship's value at +0x944 (tShieldGroup reads the same
// offset as a 1-based index); m6ac is the ship.
// FUNCTION: STARFLEETOP 0x0044b090
float tShipSystemsExt::vfunction47()
{
    float factor[6] = { 3.0f, 1.5f, 1.0f, 0.5f, 0.0f, 0.0f };
    return factor[((tEntityShip*)m6ac)->field_944 - 1];
}

// FUNCTION: STARFLEETOP 0x0044b0cc
float tShipSystemsExt::vfunction48()
{
    return m9b8;
}

// FUNCTION: STARFLEETOP 0x0044b0d3
float tShipSystemsExt::vfunction49()
{
    // HYPOTHESIS: slot 88 returns the system at +0x5b8 as an int.
    tIndividualShipSystem* system = (tIndividualShipSystem*)vfunction88();
    if (system != 0)
        return system->vfunction72();
    return 0.0f;
}

// FUNCTION: STARFLEETOP 0x0044b0f0
float tShipSystemsExt::vfunction51( int param_1 )
{
    // MATCH-ONLY: a pointer to the member, so the call goes through the list's vtable.
    tIndividualShipSystemList* list = &m04;
    float value = list->vfunction32(param_1);
    if (param_1 == 1)
        value += m7b0;
    else if (param_1 == 4)
        value += m7f8;
    return value;
}

// FUNCTION: STARFLEETOP 0x0044b53e
int tShipSystemsExt::vfunction146( int param_1, int param_2 )
{
    unsigned char result = 0xff;
    if (param_1 < 97 && param_1 >= 0)
    {
        // HYPOTHESIS: a table of 97 system pointers starting at +0x584; it overlaps members the
        // class header declares after m584 (m5cc, m6ac), which may be entries of it.
        tIndividualShipSystem** system = (tIndividualShipSystem**)m584 + param_1;
        if (*system != 0)
        {
            unsigned char left = (unsigned char)param_2;
            while (left--)
            {
                (*system)->vfunction51();
                (*system)->vfunction51();
                result = (*system)->vfunction56();
            }
        }
    }
    return result;
}

// FUNCTION: STARFLEETOP 0x0044b59a
void tShipSystemsExt::vfunction176( int param_1 )
{
    // HYPOTHESIS: the total at +0x9a0 is unsigned (it is converted as one).
    unsigned long total = m9a0;
    int change = (int)(-0.05f * total) - (int)(-0.05f * (total + param_1));
    if (change != 0)
        vfunction175(change);
    m9a0 += param_1;
}

// HYPOTHESIS: a random named point of the ship's model ("A1" to "A3" style: a letter from the
// bit index of param_1 and a number from 1 to 3); the slot returns int* in the class header.
// HYPOTHESIS: the meaning; slot 84 returns the marines' counts as an int, as in 0x004509ac.
// FUNCTION: STARFLEETOP 0x0044b5fe
void tShipSystemsExt::vfunction175( int param_1 )
{
    fn_004a9803_Object* marines = (fn_004a9803_Object*)vfunction84();
    if (marines != 0)
    {
        int count = marines->fn_004380e2(1);
        if (count > 2)
        {
            int spare = count - param_1 - 2;
            if (spare < 0)
                param_1 += spare;
            marines->fn_0043800f(param_1);
        }
    }
}

// FUNCTION: STARFLEETOP 0x0044b637
int* tShipSystemsExt::vfunction157( short param_1 )
{
    static tPoint3 point;
    char name[16];
    char letter = fn_00454339(param_1) + '@';
    sprintf(name, "%c%d", letter, (int)(frand() * 3.0f + 1.0f));
    tObject_00413a8d_arg* model = (tObject_00413a8d_arg*)fn_004b94dc((void*)m6ac);
    if (model != 0)
        model->vfunction10(&point, name);
    return (int*)&point;
}

// FUNCTION: STARFLEETOP 0x0044b6bf
void tShipSystemsExt::vfunction46( int param_1 )
{
    vfunction45(true);
}
