// Unit:      unsorted/fn_00448BFE.cpp
// Functions: 0x00448bfe to 0x00448f70, 23 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tShipSystemsFighter.h"
#include "unsorted/tShipSystemsExt.h"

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
