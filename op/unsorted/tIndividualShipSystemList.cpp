//	tIndividualShipSystemList.cpp: tIndividualShipSystemList members.
// Evidence:  class (original file unknown)

#include "unsorted/tIndividualShipSystemList.h"
#include "unsorted/tIndividualShipSystem.h"

// FUNCTION: STARFLEETOP 0x00453c0a
void tIndividualShipSystemList::vfunction34()
{
    for (tIndividualShipSystem* pSystem = vfunction2(); pSystem; pSystem = vfunction5(pSystem))
        pSystem->vfunction78();
}

// FUNCTION: STARFLEETOP 0x00453c30
void tIndividualShipSystemList::vfunction35(float param_1)
{
    for (tIndividualShipSystem* pSystem = vfunction2(); pSystem; pSystem = vfunction5(pSystem))
        pSystem->vfunction77(param_1);
}

// FUNCTION: STARFLEETOP 0x00454291
float tIndividualShipSystemList::vfunction32(int param_1)
{
    if (param_1 == 0)
        return field_528;
    else if (param_1 == 2)
        return field_498;
    else if (param_1 == 3)
        return field_4e0;
    return 0.0f;
}
