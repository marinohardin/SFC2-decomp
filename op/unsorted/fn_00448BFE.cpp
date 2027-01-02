// Unit:      unsorted/fn_00448BFE.cpp
// Functions: 0x00448bfe to 0x00448f70, 23 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tShipSystemsFighter.h"
#include "unsorted/tShipSystemsExt.h"
#include "unsorted/fn_0040ce21_type.h"
#include "unsorted/tDroneRack.h"
#include "unsorted/tWeaponMgr__tWeaponCreator.h"
#include "unsorted/fn_004572d6_Object.h"
#include "unsorted/fn_00442325_Object.h"
#include "unsorted/fn_00457d02_Object.h"

void fn_005d80e0( void * );
typedef void (__fastcall *fn_005d80e0_Call)( void * );

// FUNCTION: STARFLEETOP 0x00448bfe
float tShipSystemsFighter::vfunction121()
{
    return vfunction120();
}

// FUNCTION: STARFLEETOP 0x00448c06
float tShipSystemsFighter::vfunction122()
{
    return vfunction118();
}

// FUNCTION: STARFLEETOP 0x00448c0e
float tShipSystemsExt::vfunction135()
{
    return vfunction134();
}

// FUNCTION: STARFLEETOP 0x00448c16
float tShipSystemsExt::vfunction136()
{
    return vfunction132();
}

// FUNCTION: STARFLEETOP 0x00448c1e
tMinMaxFloat* tShipSystemsExt::vfunction123()
{
    return &m6c8;
}

// HYPOTHESIS: the return type; the original returns the address of m6f4.
// FUNCTION: STARFLEETOP 0x00448c25
tMinMaxFloat* tShipSystemsExt::vfunction137()
{
    return &m6f4;
}

// FUNCTION: STARFLEETOP 0x00448c2c
tIndividualShipSystemList* tShipSystemsExt::vfunction147()
{
    return &m04;
}

// FUNCTION: STARFLEETOP 0x00448c30
char tShipSystemsExt::vfunction143()
{
    return m940;
}

// FUNCTION: STARFLEETOP 0x00448c37
void tShipSystemsExt::vfunction144( char param_1 )
{
    m940 = param_1;
}

// FUNCTION: STARFLEETOP 0x00448c44
int* tShipSystemsExt::vfunction152( int* param_1 )
{
    *param_1 = 3;
    return m9a4;
}

// FUNCTION: STARFLEETOP 0x00448c57
int tShipSystemsExt::vfunction155()
{
    return m9b0;
}

// FUNCTION: STARFLEETOP 0x00448c5e
int tShipSystemsExt::vfunction156()
{
    return m9b4;
}

// FUNCTION: STARFLEETOP 0x00448c65
void tShipSystemsExt::vfunction160( char param_1 )
{
    m9c1 = param_1;
}

// FUNCTION: STARFLEETOP 0x00448c72
char tShipSystemsExt::vfunction161()
{
    return m9c1;
}

// FUNCTION: STARFLEETOP 0x00448c79
// FUNCTION: STARFLEETOP 0x00448c95
tShipSystemsExt::~tShipSystemsExt()
{
    tIndividualShipSystemList* list = &m04;
    list->vfunction24();
}

// FUNCTION: STARFLEETOP 0x00448e37
int tShipSystemsExt::vfunction165()
{
    return m950;
}

// FUNCTION: STARFLEETOP 0x00448e3e
void tShipSystemsExt::vfunction166( int param_1 )
{
    m950 = param_1;
}

// HYPOTHESIS: the parameters' types; 1 picks the fighter's systems.
// FUNCTION: STARFLEETOP 0x00448e4b
tShipSystems* fn_00448e4b( unsigned long param_1, int param_2 )
{
    switch( param_2 )
    {
    case 1:
        return new tShipSystemsFighter( param_1 );
    default:
        return new tShipSystemsExt( param_1 );
    }
}

// FUNCTION: STARFLEETOP 0x00448eb0
void tShipSystemsExt::vfunction150( float param_1 )
{
    tIndividualShipSystemList* list = &m04;
    if( param_1 == 1.0f )
        list->vfunction34();
    else
        list->vfunction35( param_1 );
    vfunction173();
    vfunction177();
}

// FUNCTION: STARFLEETOP 0x00448ef5
int tShipSystemsExt::vfunction151()
{
    return m04.fn_00453cb7();
}

// FUNCTION: STARFLEETOP 0x00448efd
void tShipSystemsExt::vfunction52()
{
    m968.fn_00442c87();
    ((fn_00442325_Object*)&m984)->fn_00442325();
    if( m964 != 0 && ((fn_00457d02_Object*)m964)->fn_00457d02() )
    {
        switch( vfunction4() )
        {
        case 2:
            if( !m964->field_4 && m964->field_5 )
            {
                m964->fn_00457fb4( 2 );
                fn_004572d6_Object* object = m964;
                if( object != 0 )
                {
                    // MATCH-ONLY: the empty body at 0x005d80e0, called with the object in ecx, as a
                    // destructor is.
                    ((fn_005d80e0_Call)fn_005d80e0)( object );
                    operator delete( object );
                }
                m964 = 0;
            }
            break;
        }
    }
}

// FUNCTION: STARFLEETOP 0x00448f70
tBaseWeapon* tShipSystemsExt::vfunction56( int param_1, int param_2, int param_3, int param_4, int param_5, int param_6 )
{
    static fn_0040ce21_type marker( "tShipSystemsExt::mNewWeapon" );
    if( param_2 < 0 )
        return 0;
    tBaseWeapon* weapon = g_0092f278.fn_004ebbd0( param_1, g_00841ddc[param_2], param_3, param_4, param_5, param_6 );
    if( weapon == 0 )
        return 0;
    m04.vfunction22( weapon );
    weapon->vfunction12( param_2 );
    weapon->field_f0 = param_5;
    ((tBaseWeapon**)m584)[param_5] = weapon;
    if( weapon->vfunction27() == true )
        vfunction119();
    if( weapon->vfunction28() == true )
        vfunction133();
    if( weapon->vfunction29() == true )
    {
        // HYPOTHESIS: slot 28 says that the weapon is a drone rack.
        tDroneRack* rack = (tDroneRack*)weapon;
        rack->fn_004db077( param_3 );
        if( rack->vfunction129() == 1 )
        {
            rack->field_4bc = 2;
            rack->fn_004db152();
        }
        else if( rack->vfunction129() == 2 )
        {
            rack->field_4bc = 3;
            rack->fn_004db152();
        }
    }
    vfunction39();
    return weapon;
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x0044907f _$E16
