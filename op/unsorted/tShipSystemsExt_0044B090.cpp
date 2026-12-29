// tShipSystemsExt_0044B090.cpp: the functions of the page at 0x0044b000 (original file unknown).

#include "unsorted/tShipSystemsExt.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tIndividualShipSystem.h"
#include "Source/entity/entity_physical.h"
#include "unsorted/fn_004a9803_Object.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tBatterySystem.h"
#include "unsorted/fn_004369e7_owner.h"
#include <stdio.h>

extern tEntityMgr g_008e1060;
extern float g_0090bee0;
// HYPOTHESIS: set while the batteries are drained; only 0x0044b121 uses it.
extern bool g_0090b4c6;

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

// HYPOTHESIS: hands out the frame's energy. vfunction2 gives what there is; vfunction47's share
// and m9b8 are taken first (their sums go to m04's m55c and m538), then the shields' minimum,
// then the systems by priority 1 to 5, with the engines and the shields at the priorities in
// m9bc. What is left charges the batteries, and what was drawn too much drains them.
// FUNCTION: STARFLEETOP 0x0044b121
void tShipSystemsExt::vfunction50()
{
    long id = ((tEntity*)m6ac)->fID;
    vfunction153();
    if ( g_008e1060.fn_004235fa( id ) )
    {
        float energy = vfunction2();
        float used = 0.0f;
        float stored = 0.0f;
        tBatterySystem* battery = (tBatterySystem*)vfunction91();
        if ( battery != 0 )
        {
            used = (char)battery->field_c0 == 1 ? battery->vfunction79() : 0.0f;
            if ( used > 0.01 )
            {
                stored = (float)battery->vfunction11();
                g_0090b4c6 = true;
            }
            else
            {
                if ( (char)battery->field_c0 == 1 )
                {
                    if ( g_0090b4c6 == true )
                    {
                        battery->vfunction63();
                        battery->vfunction62();
                    }
                    g_0090b4c6 = false;
                }
                stored = 0.0f;
            }
        }
        float frame = g_0090bee0;
        tMinMaxFloat* needed = &m04.m55c;
        needed->vfunction3( 0.0f );
        tMinMaxFloat* given = &m04.m538;
        given->vfunction3( 0.0f );
        int level = ((tEntityShip*)m6ac)->field_944;
        float support = vfunction47();
        needed->vfunction3( support );
        if ( level - 1 >= 0 )
        {
            if ( energy - support > 0.0f )
            {
                energy -= support;
                given->vfunction3( support );
            }
        }
        float share = m9b8;
        needed->vfunction3( share + needed->m18 );
        if ( energy - m9b8 >= 0.0f )
        {
            energy -= m9b8;
            float share = m9b8;
            given->vfunction3( share + given->m18 );
        }
        else
        {
            energy = 0.0f;
        }
        float neededBase = m04.m55c.m18;
        float givenBase = m04.m538.m18;
        (&m04.m434)->vfunction3( 0.0f );
        energy = fn_0044ade9( energy, frame );
        tIndividualShipSystemList* list = &m04;
        energy = list->vfunction29( energy, &used, frame );
        for ( unsigned char i = 1; i <= 5; i++ )
        {
            if ( ((tEntityShip*)m6ac)->field_8b8 > 0.0f && i == (unsigned char)m9bc[1] )
                energy = fn_0044acb5( energy, frame );
            // MATCH-ONLY: the priority passed as the bool the slot is declared with, unconverted.
            energy = list->vfunction30( energy, &used, frame, *(bool*)&i );
            if ( i == (unsigned char)m9bc[4] )
                energy = fn_0044aed3( energy, frame );
        }
        (&m840)->vfunction3( energy );
        (&m864)->vfunction3( (float)m7f8 + (float)m7b0 + (float)m04.m434 + neededBase );
        (&m888)->vfunction3( (float)m7d4 + (float)m78c + (float)m04.m410 + givenBase );
        int missing = (int)(float)m864 - (int)(float)m888;
        if ( missing < 0 )
            missing = 0;
        if ( energy > 0.0f && energy > (float)missing )
        {
            if ( battery != 0 )
                ((fn_004369e7_owner*)battery)->fn_00436945( energy - (float)missing, frame );
        }
        else if ( stored > used )
        {
            if ( battery != 0 )
                ((fn_004369e7_owner*)battery)->fn_004369a3( stored - used, frame );
        }
        if ( battery != 0 )
            (&m8d0)->vfunction3( battery->field_9c.get_m1c() != 0.0f ? (float)battery->field_9c / battery->field_9c.get_m1c() : 0.0f );
        else if ( m8d0.m18 != 0.0f )
            (&m8d0)->vfunction3( 0.0f );
    }
    float energy = vfunction2();
    float frame = g_0090bee0;
    energy = fn_0044ade9( energy, frame );
    fn_0044acb5( energy, frame );
    tIndividualShipSystemList* list = &m04;
    tIndividualShipSystem* system = (tIndividualShipSystem*)list->vfunction3();
    while ( system != 0 )
    {
        system->vfunction40( frame );
        system = (tIndividualShipSystem*)list->mGetNextListMember( system );
    }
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
