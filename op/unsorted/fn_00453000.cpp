#include "unsorted/tIndividualShipSystem.h"
#include "unsorted/tIndividualShipSystemList.h"

// FUNCTION: STARFLEETOP 0x00453263
void tIndividualShipSystem::vfunction20(int param_1, unsigned int param_2)
{
    unsigned int flags = 2;
    param_2 |= flags;
    if ((param_2 & 4) > 0) {
        flags = 6;
    }
    if (field_46) {
        vfunction22(param_1, param_2, flags);
    }
}

// FUNCTION: STARFLEETOP 0x0045328b
void tIndividualShipSystem::vfunction21(int param_1, unsigned int param_2)
{
    unsigned int flags = 1;
    if ((param_2 & 4) > 0) {
        flags = 5;
    }
    vfunction22(param_1, param_2, flags);
}

// FUNCTION: STARFLEETOP 0x004532a9
unsigned int tIndividualShipSystemList::vfunction25(int param_1, unsigned int param_2, unsigned int param_3)
{
    if (param_3 & 2) {
        tIndividualShipSystem* pSystem = (tIndividualShipSystem*)vfunction3();
        while (pSystem) {
            pSystem->vfunction22(param_1, param_2 | 2, param_3);
            pSystem = (tIndividualShipSystem*)mGetNextListMember(pSystem);
        }
    } else {
        while (*(int*)(param_1 + 0xc) - *(int*)(param_1 + 8) > 0) {
            long id = fn_00452f97(*(tSFCStream*)param_1, param_2, param_3);
            tIndividualShipSystem* pSystem = vfunction33(id);
            if (pSystem)
                pSystem->vfunction21(param_1, param_2);
        }
    }
    return param_2;
}

// HYPOTHESIS: param_1 is a stream whose dwords at +4 and +0x10 bound its buffer and +8, +0xc
// its used part; members are written until more than half the buffer is used, or one only
// when param_2 is set.
// FUNCTION: STARFLEETOP 0x00453326
tIndividualShipSystem* tIndividualShipSystemList::vfunction27(int param_1, int param_2, tIndividualShipSystem* param_3)
{
    tIndividualShipSystem* pSystem = param_3 ? param_3 : (tIndividualShipSystem*)vfunction3();
    int half = (*(int*)(param_1 + 0x10) - *(int*)(param_1 + 4)) >> 1;
    while (pSystem) {
        pSystem->vfunction20(param_1, param_2);
        int used = *(int*)(param_1 + 0xc) - *(int*)(param_1 + 8);
        pSystem = (tIndividualShipSystem*)mGetNextListMember(pSystem);
        if (half < used)
            return pSystem;
        if (param_2)
            return pSystem;
        // MATCH-ONLY: the redundant null test gives the original's separate test before the jump back.
        if (!pSystem)
            break;
    }
    return 0;
}

// FUNCTION: STARFLEETOP 0x00453385
void tIndividualShipSystemList::vfunction26(int param_1, unsigned int param_2)
{
    while (*(int*)(param_1 + 0xc) - *(int*)(param_1 + 8) > 0) {
        unsigned int flags = 1;
        if ((param_2 & 4) > 0) {
            flags = 5;
        }
        long id = fn_00452f97(*(tSFCStream*)param_1, param_2, flags);
        tIndividualShipSystem* pSystem = vfunction33(id);
        if (pSystem)
            pSystem->vfunction21(param_1, param_2);
    }
}
