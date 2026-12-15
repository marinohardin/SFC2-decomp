// fn_0044B000.cpp: the functions of the page at 0x0044b000 (original file unknown).

#include "unsorted/tShipSystemsExt.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tIndividualShipSystem.h"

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

// FUNCTION: STARFLEETOP 0x0044b6bf
void tShipSystemsExt::vfunction46( int param_1 )
{
    vfunction45(true);
}
