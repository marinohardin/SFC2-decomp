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
