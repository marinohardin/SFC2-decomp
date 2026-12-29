// Unit:      unsorted/tShipSystemsFighter_00445039.cpp
// Functions: 0x00445039 to 0x00445464, 23 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tShipSystemsFighter.h"
#include "unsorted/tSensorGroupSystem.h"
#include "unsorted/tIndividualShipSystem.h"
#include "unsorted/tEntity.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tBaseWeapon.h"
#include "unsorted/fn_0090be9c_type.h"

extern tEntityMgr g_008e1060;
extern double g_0090bef0;

// HYPOTHESIS: the types; the original loads the float at 0x007959cc and pops two dword
// arguments it does not read.
// FUNCTION: STARFLEETOP 0x00445039
float tShipSystemsFighter::vfunction110( int, int )
{
    return 1.0f;
}

// HYPOTHESIS: param_1 is the other ship's systems object; the slot's declared type is int.
// The slot returns the sensor group's result; the original zeroes eax on the null path.
//
// FUNCTION: STARFLEETOP 0x00445042
int tShipSystemsFighter::vfunction112( int param_1, int param_2 )
{
    tSensorGroupSystem* sensors = (tSensorGroupSystem*)((tShipSystems*)param_1)->vfunction85();
    if ( sensors != 0 )
        return sensors->fn_0043f71b( param_1, param_2 );
    return 0;
}


// FUNCTION: STARFLEETOP 0x00445069
float tShipSystemsFighter::vfunction113()
{
    return m18;
}

// FUNCTION: STARFLEETOP 0x0044506d
void tShipSystemsFighter::vfunction114( float param_1 )
{
    m18.vfunction3( param_1 );
}

// FUNCTION: STARFLEETOP 0x00445081
void tShipSystemsFighter::vfunction115( float param_1 )
{
    m3c += param_1;
    if ( m3c > m40 )
    {
        m3c = m40;
    }
}

// FUNCTION: STARFLEETOP 0x0044509c
void tShipSystemsFighter::vfunction116( float param_1 )
{
    m3c -= param_1;
    if ( m3c < 0.0f )
    {
        m3c = 0.0f;
    }
}

// FUNCTION: STARFLEETOP 0x004450b9
void tShipSystemsFighter::vfunction117( float param_1 )
{
    m3c = param_1;
    if ( m3c > m40 )
    {
        m3c = m40;
    }
    if ( m3c < 0.0f )
    {
        m3c = 0.0f;
    }
}

// FUNCTION: STARFLEETOP 0x004450e4
float tShipSystemsFighter::vfunction118()
{
    return m3c;
}

// HYPOTHESIS: +0x688 (m5c4 + 0xc4) holds 24 system pointers, as in tShipSystemsExt's same slot;
// m40 becomes the sum over the active ones of slot 11 times slot 68.
// FUNCTION: STARFLEETOP 0x004450e8
void tShipSystemsFighter::vfunction119()
{
    m40 = 0.0f;
    for ( int i = 0; i < 24; i++ )
    {
        tIndividualShipSystem* system = ((tIndividualShipSystem**)(m5c4 + 0xc4))[i];
        if ( system != 0 )
        {
            if ( system->vfunction27() == true )
            {
                m40 += system->vfunction11() * system->vfunction68();
            }
        }
    }
}

// FUNCTION: STARFLEETOP 0x00445145
float tShipSystemsFighter::vfunction120()
{
    return m40;
}

// HYPOTHESIS: the 24 system pointers at +0x688 (m5c4 + 0xc4), as in slot 119; the result sums slot 10 times
// slot 68 over those that pass slots 64 and 27.
// FUNCTION: STARFLEETOP 0x00445149
float tShipSystemsFighter::vfunction124()
{
    float total = 0.0f;
    for ( int i = 0; i < 24; i++ )
    {
        tIndividualShipSystem* system = ((tIndividualShipSystem**)(m5c4 + 0xc4))[i];
        if ( system != 0 )
        {
            if ( system->vfunction64() == true && system->vfunction27() == true )
            {
                total += system->vfunction10() * system->vfunction68();
            }
        }
    }
    return total;
}

// HYPOTHESIS: the 24 pointers at +0x688 are weapons (slot 133 is tBaseWeapon's); the sum skips
// those for which it is true.
// FUNCTION: STARFLEETOP 0x004451af
float tShipSystemsFighter::vfunction125()
{
    float total = 0.0f;
    for ( int i = 0; i < 24; i++ )
    {
        tBaseWeapon* weapon = ((tBaseWeapon**)(m5c4 + 0xc4))[i];
        if ( weapon != 0 )
        {
            if ( weapon->vfunction64() == true && weapon->vfunction27() == true && weapon->vfunction134() == false )
            {
                total += weapon->vfunction10() * weapon->vfunction68();
            }
        }
    }
    return total;
}

// HYPOTHESIS: the dword at m5c4 + 0x30 (+0x5f4) is a ship system; its slot 55 is the current
// level. m82c scales it and 128 is taken off for each count in m820.
// FUNCTION: STARFLEETOP 0x00445223
int tShipSystemsFighter::vfunction142()
{
    return ((tIndividualShipSystem**)m5c4)[12]->vfunction56() * m82c - m820 * 128;
}

// HYPOTHESIS: the parameter types; param_2 is an amount (compared unsigned) that fills m820 up to
// m82c, each fill counting one loss for slot 173. The first and last parameters are not read.
// FUNCTION: STARFLEETOP 0x0044524b
bool tShipSystemsFighter::vfunction145( int param_1, unsigned int param_2, int param_3, int param_4, int param_5 )
{
    int count = 0;
    if ( g_0090bef0 > m830 || param_4 == 16 )
    {
        m14++;
        vfunction153();
    }
    vfunction154( param_2 );
    g_0090be9c->vfunction3( param_3 );
    for ( int i = m808 - 1; i >= 0; i-- )
    {
        if ( param_2 == 0 )
            break;
        if ( param_2 >= (unsigned int)( m82c - m820 ) )
        {
            if ( param_4 == 8 || param_4 == 11 )
                param_2 += m820 - m82c;
            else
                param_2 = 0;
            m820 = 0;
            count++;
        }
        else
        {
            m820 += param_2;
            param_2 = 0;
        }
    }
    if ( count > 0 )
    {
        vfunction173( count );
    }
    return false;
}

// HYPOTHESIS: m808 counts groups of five entries in 0x31..0x49 of m5c4; slot 99 is called on
// the weapons past them.
// FUNCTION: STARFLEETOP 0x00445303
void tShipSystemsFighter::vfunction173( int param_1 )
{
    ((tIndividualShipSystem**)m5c4)[12]->vfunction53( param_1 * 2 );
    m808 = ((tIndividualShipSystem**)m5c4)[12]->vfunction10();
    for ( int i = m808 * 5 + 0x31; i < 0x4a; i++ )
    {
        tBaseWeapon* weapon = ((tBaseWeapon**)m5c4)[i];
        if ( weapon != 0 )
        {
            weapon->vfunction100();
        }
    }
    if ( m808 <= 0 )
    {
        ((tIndividualShipSystem**)m5c4)[12]->vfunction59( 0 );
    }
}

// HYPOTHESIS: the block at m5c4 begins with ints indexed by 0x31..0x49.
// FUNCTION: STARFLEETOP 0x00445375
int tShipSystemsFighter::vfunction148( int param_1 )
{
    if ( param_1 >= 0x31 && param_1 < 0x4a )
    {
        return ((int*)m5c4)[param_1];
    }
    return 0;
}

// FUNCTION: STARFLEETOP 0x00445391
void tShipSystemsFighter::vfunction154( int param_1 )
{
    m04 += param_1;
}

// FUNCTION: STARFLEETOP 0x0044539b
void tShipSystemsFighter::vfunction153()
{
    if ( m10 != m14 )
    {
        m10 = m14;
        m0c = m08;
        m08 = m04;
        m04 = 0;
    }
}

// HYPOTHESIS: m6ec is the owning ship; the dword at m5c4 + 0x30 (+0x5f4) is a ship system.
// FUNCTION: STARFLEETOP 0x004453b7
bool tShipSystemsFighter::vfunction17()
{
    if ( g_008e1060.fn_004235fa( ((tEntity*)m6ec)->fID ) )
    {
        tIndividualShipSystem* system = ((tIndividualShipSystem**)m5c4)[12];
        if ( system != 0 && system->vfunction56() < 1 )
        {
            return true;
        }
    }
    return false;
}

// FUNCTION: STARFLEETOP 0x004453f0
void tShipSystemsFighter::vfunction141( int param_1 )
{
    m7e4.vfunction4( param_1 );
    m778.vfunction4( param_1 );
    m44.vfunction28( param_1 );
}

// FUNCTION: STARFLEETOP 0x0044543a
int tShipSystemsFighter::vfunction149( int param_1 )
{
    if ( param_1 >= 0 && param_1 < 0x4a )
    {
        return ((int*)m5c4)[param_1];
    }
    return 0;
}

// FUNCTION: STARFLEETOP 0x00445455
void tShipSystemsFighter::vfunction162( short param_1 )
{
    m82c = param_1;
}

// HYPOTHESIS: m6ec is the owning ship; the class that holds the float at +0x8b8 is not declared.
// FUNCTION: STARFLEETOP 0x00445464
void tShipSystemsFighter::vfunction169( int param_1 )
{
    if ( m6ec != 0 )
    {
        *(float*)((char*)m6ec + 0x8b8) = param_1 * 10;
    }
}
