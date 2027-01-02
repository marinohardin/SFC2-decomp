// fn_0044B000.cpp: the functions of the page at 0x0044b000 (original file unknown).

#include "unsorted/tShipSystemsExt.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tIndividualShipSystem.h"
#include "Source/entity/entity_physical.h"
#include "unsorted/fn_004a9803_Object.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tBatterySystem.h"
#include "unsorted/fn_004369e7_owner.h"
#include "unsorted/tBaseWeapon.h"
#include "unsorted/tShieldGroup.h"
#include "unsorted/tAIHelmOfficer.h"
#include "unsorted/tScrollText_Base.h"
#include "unsorted/tObject_0040ce21.h"
#include "unsorted/fn_0090be9c_type.h"
#include "Tiger/tcrandsequence.h"
#include <stdio.h>
#include <string.h>

// MATCH-ONLY: 0x0044b6cc clears its table inline.
#pragma intrinsic(memset)

extern tEntityMgr g_008e1060;
extern float g_0090bee0;
// HYPOTHESIS: set while the batteries are drained; only 0x0044b121 uses it.
extern bool g_0090b4c6;
extern double g_0090bef0;
extern tScrollText_Base* g_0096908c;
extern const char g_0079d520[];
extern float g_00795bf0;
extern double g_0079de48;
extern float g_0079de40;
// HYPOTHESIS: a multiplier for every hit, used when it is above zero.
extern char g_00840d02;
// HYPOTHESIS: the damage chart: a row for each roll of two dice (0 to 10), 13 systems to a row. The
// low seven bits are the system's number; bit 7 marks an entry that takes one hit a volley.
extern int g_00840d04[11][13];
// HYPOTHESIS: the column each row of the chart has reached in this volley.
extern int g_0090b428[11];

int fn_00454339(short);
float frand();
int __fastcall fn_004b94dc(void *self);

class fn_0044c185_object;
void FUN_0044c185(fn_0044c185_object * object);
void FUN_0044c308(fn_0044c185_object * object);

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

// The exit destructor of `point`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x0044b6be _$E15

// FUNCTION: STARFLEETOP 0x0044b6bf
void tShipSystemsExt::vfunction46( int param_1 )
{
    vfunction45(true);
}

// HYPOTHESIS: a volley hits the ship: param_1 is the direction, param_2 the amount, param_3 the
// seed and param_4 the kind of damage. The shields take their part first (what they took goes to
// m9b0, what came through to m9b4), then the armor, and each point left is a roll on the chart.
// FUNCTION: STARFLEETOP 0x0044b6cc
bool tShipSystemsExt::vfunction145( int param_1, unsigned int param_2, int param_3, int param_4, int param_5 )
{
    m9b0 = 0;
    m9b4 = 0;
    int amount = param_2;
    int id = ((tEntity*)m6ac)->fID;
    if ( g_00840d02 > 0 )
        param_2 = g_00840d02 * param_2;
    if ( g_0090bef0 > m938 || param_4 == 16 )
    {
        m944++;
        vfunction153();
        double now = g_0090bef0;
        memset( g_0090b428, 0, sizeof( g_0090b428 ) );
        m938 = now + 0.05;
        m94d = 0;
        m94e = 0;
        m954 = 0;
        m958 = 0;
    }
    ((tCRandomSequence*)g_0090be9c)->mSetSeed( param_3 );
    if ( ((tIndividualShipSystem**)m584)[12] == 0 )
        return false;
    if ( ((tIndividualShipSystem**)m584)[12]->vfunction56() < 1 )
        return false;

    bool result = false;
    tShieldGroup* shields = ((tShieldGroup**)m584)[28];
    int hits = param_2;
    int facing;
    switch ( param_4 )
    {
    case 0:
        facing = fn_00454339( param_1 );
        break;
    case 1:
    case 6:
    case 7:
        facing = 0;
        break;
    case 2:
        facing = 0x40;
        break;
    case 3:
        facing = 0x3f;
        break;
    default:
        facing = fn_00454339( param_1 );
        break;
    }
    m9b0 = 0;
    m9b4 = 0;
    if ( param_4 == 11 && id == ((tObject_00525081*)&g_008e1060)->fn_00525081() )
        g_0096908c->vfunction6( "ShipCaught", (long)g_0079d520, g_00795bf0 );

    if ( shields != 0 )
    {
        if ( param_4 == 9 || param_4 == 10 || param_4 == 11 )
        {
            unsigned int third = param_2 / 3;
            hits = shields->vfunction89( facing, third << 6 ) >> 6;
            if ( param_4 != 12 )
                m9b0 = third - hits;
            else
                m9b0 = 0;
            if ( m9b0 == 0 )
                hits *= 3;
        }
        else if ( param_4 == 14 )
        {
            int quarter = param_2 >> 2;
            if ( quarter < 1 )
                quarter = 1;
            param_2 -= quarter;
            if ( param_2 < 1 )
                param_2 = 1;
            hits = ( shields->vfunction89( facing, param_2 << 6 ) >> 6 ) + quarter;
            m9b0 = param_2 - hits;
        }
        else
        {
            hits = shields->vfunction89( facing, param_2 << 6 );
            fn_0044d38c( facing );
            hits >>= 6;
            if ( param_4 == 12 )
                m9b0 = 0;
            else
                m9b0 = param_2 - hits;
        }
        fn_0044d38c( facing );
    }
    if ( m9b0 > 0 && m94e == 0 )
    {
        if ( m9b0 > 7 )
            g_0084b47c->vfunction7( 0x4b, id );
        else
            g_0084b47c->vfunction7( 0x4a, id );
        m94d++;
    }
    if ( hits != param_2 )
        result = true;
    if ( hits > 0 && param_4 == 13 )
    {
        tIndividualShipSystem** list = (tIndividualShipSystem**)vfunction58();
        for ( int i = 0; i < amount; i++ )
        {
            tIndividualShipSystem* system = 0;
            for ( int tries = 0; system == 0 && tries < 5; tries++ )
            {
                tIndividualShipSystem* pick = list[(int)((tCRandomSequence*)g_0090be9c)->mGetRandomInteger( 25 )];
                if ( pick != 0 )
                    system = pick;
            }
            if ( system != 0 && system->vfunction13() != 0x18 )
                ((tRepairableShipSystem*)system)->vfunction88();
        }
    }
    if ( param_4 == 15 )
    {
        if ( m6ac != 0 )
            ((tEntityShip*)m6ac)->fn_0041a061();
    }
    if ( param_4 != 12 )
        m9b4 = hits;
    else
        m9b4 = 0;
    if ( hits > 7 && m94d == 0 )
    {
        g_0084b47c->vfunction7( 0x4e, id );
        m94e++;
    }
    else if ( hits > 0 && m94d == 0 )
    {
        g_0084b47c->vfunction7( 0x4d, id );
        m94e++;
    }
    param_2 = hits;
    vfunction154( hits );
    if ( hits != 0 )
    {
        fn_0044d272( ((tEntity*)m6ac)->fID, param_1, hits, param_3, m944 );
        if ( param_4 != 7 )
        {
            if ( frand() > 0.8f )
                FUN_0044c185( (fn_0044c185_object*)m6ac );
            FUN_0044c308( (fn_0044c185_object*)m6ac );
        }
    }

    tIndividualShipSystem* armor = (tIndividualShipSystem*)vfunction95();
    while ( param_2 > 0 && armor != 0 && armor->vfunction56() > 0 )
    {
        armor->vfunction51();
        param_2--;
    }
    vfunction176( param_2 );

    tIndividualShipSystem* target = 0;
    int kind;
    for ( unsigned int i = 0; i < param_2; i++ )
    {
        char done = 0;
        int roll;
        if ( param_4 != 5 && param_4 != 6 && param_4 != 7 )
        {
            roll = ((tCRandomSequence*)g_0090be9c)->mGetRandomInteger( 6 ) + 1;
            roll += 1 - ((tCRandomSequence*)g_0090be9c)->mGetRandomInteger( -6 );
            roll -= 2;
        }
        else
        {
            int die = 1 - (int)((tCRandomSequence*)g_0090be9c)->mGetRandomInteger( -6 );
            if ( die >= 3 || die <= 5 )
                done = 1;
            if ( die == 1 )
            {
                roll = ((tCRandomSequence*)g_0090be9c)->mGetRandomInteger( 6 ) + 1;
                roll += 1 - ((tCRandomSequence*)g_0090be9c)->mGetRandomInteger( -6 );
                switch ( roll )
                {
                case 2:
                case 12:
                    target = (tIndividualShipSystem*)vfunction64();
                    break;
                case 3:
                    target = (tIndividualShipSystem*)vfunction69();
                    break;
                case 4:
                {
                    int next = 0x31 - (int)((tCRandomSequence*)g_0090be9c)->mGetRandomInteger( -10 );
                    for ( int count = 0x31; count <= 0x3a; count++, next++ )
                    {
                        if ( next > 0x3a )
                            next = 0x31;
                        tBaseWeapon* weapon = dynamic_cast<tBaseWeapon*>( ((tIndividualShipSystem**)m584)[next] );
                        if ( weapon != 0 && weapon->vfunction31() == true && weapon->vfunction131( param_1 ) == true && weapon->vfunction56() > 0 && !weapon->vfunction97() )
                        {
                            target = weapon;
                            count = 0x3b;
                        }
                    }
                    break;
                }
                case 7:
                {
                    int next = 0x3b - (int)((tCRandomSequence*)g_0090be9c)->mGetRandomInteger( -15 );
                    for ( int count = 0x3b; count <= 0x49; count++, next++ )
                    {
                        if ( next > 0x49 )
                            next = 0x3b;
                        tBaseWeapon* weapon = dynamic_cast<tBaseWeapon*>( ((tIndividualShipSystem**)m584)[next] );
                        if ( weapon != 0 && weapon->vfunction56() > 0 && !weapon->vfunction97() && weapon->vfunction131( param_1 ) == true )
                        {
                            target = weapon;
                            count = 0x4a;
                            static tObject_0040ce21 marker( "Blah Blash Bluie:)!" );
                        }
                    }
                    break;
                }
                case 10:
                {
                    int next = 0x31 - (int)((tCRandomSequence*)g_0090be9c)->mGetRandomInteger( -10 );
                    for ( int count = 0x31; count <= 0x3a; count++, next++ )
                    {
                        if ( next > 0x3a )
                            next = 0x31;
                        tBaseWeapon* weapon = dynamic_cast<tBaseWeapon*>( ((tIndividualShipSystem**)m584)[next] );
                        if ( weapon != 0 && weapon->vfunction32() == true && weapon->vfunction56() > 0 && !weapon->vfunction97() )
                        {
                            target = weapon;
                            count = 0x3b;
                        }
                    }
                    break;
                }
                case 11:
                    target = (tIndividualShipSystem*)vfunction68();
                    break;
                }
                done = 1;
            }
            else if ( die == 2 )
            {
                roll = 1 - (int)((tCRandomSequence*)g_0090be9c)->mGetRandomInteger( -6 );
                switch ( roll )
                {
                case 1:
                    if ( m5cc != 0 )
                        target = *(tIndividualShipSystem**)( (char*)m5cc + 0x64 );
                    break;
                case 2:
                    if ( m5cc != 0 )
                        target = *(tIndividualShipSystem**)( (char*)m5cc + 0x68 );
                    break;
                case 3:
                case 4:
                {
                    float scaled;
                    if ( ( scaled = (float)( (double)(short)param_1 * g_0079de48 ) ) < g_0079de40 )
                    {
                        target = (tIndividualShipSystem*)vfunction60();
                        if ( target == 0 )
                        {
                            target = (tIndividualShipSystem*)vfunction59();
                            if ( target == 0 )
                                target = (tIndividualShipSystem*)vfunction61();
                        }
                    }
                    else
                    {
                        target = (tIndividualShipSystem*)vfunction59();
                        if ( target == 0 )
                        {
                            target = (tIndividualShipSystem*)vfunction60();
                            if ( target == 0 )
                                target = (tIndividualShipSystem*)vfunction61();
                        }
                    }
                    break;
                }
                }
                done = 1;
            }
            else
            {
                roll = ((tCRandomSequence*)g_0090be9c)->mGetRandomInteger( 6 ) + 1;
                roll += 1 - ((tCRandomSequence*)g_0090be9c)->mGetRandomInteger( -6 );
                roll -= 2;
            }
            if ( target != 0 )
                target->vfunction51();
        }
        while ( !done && roll < 11 )
        {
            int* column = &g_0090b428[roll];
            if ( *column >= 13 )
                break;
            kind = g_00840d04[roll][*column] & 0x7f;
            done = fn_0044c35d( kind, param_1, 1 );
            if ( ((tIndividualShipSystem**)m584)[12] != 0 && ((tIndividualShipSystem**)m584)[12]->vfunction56() < 1 )
            {
                FUN_0044cfc2( kind, roll, 1 );
                return result;
            }
            if ( !done )
                ( *column )++;
            else if ( g_00840d04[roll][*column] & 0x80 )
                ( *column )++;
        }
        FUN_0044cfc2( kind, roll, 0 );
    }
    vfunction173();
    vfunction177();
    return result;
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x0044c35c _$E17
