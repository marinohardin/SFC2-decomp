// tAuxilliaryControlSystem: a ship's auxiliary control (a repairable ship system).
// Original file unknown; class layout reconstructed from the constructor only.

#include "unsorted/tAuxilliaryControlSystem.h"

class tSFCStream;

// 0x0040eafc (unsorted/fn_0040D63F.cpp): saves or loads one flag under a name.
void fn_0040eafc(unsigned char* value, tSFCStream& buf, unsigned char flags, char* name);

// FUNCTION: STARFLEETOP 0x00436dfe
// HYPOTHESIS: the arguments as tBridgeSystem's constructor takes them.
tAuxilliaryControlSystem::tAuxilliaryControlSystem(int param_1, int param_2, int* param_3, int param_4)
{
    field_78 = 0;
    field_28 = param_2;
    field_2c = (fn_owner_type*)param_1;
    field_0c = 0x61;
    field_1c = 0x14;
    vfunction94(6, -1);
    // HYPOTHESIS: dispatched through the vftable in the original, as in tBridgeSystem's.
    tIndividualShipSystem* system = this;
    system->vfunction49(param_3[2] - field_14);
    system->vfunction47(param_3[1] - field_10);
    field_78 = 6;
    vfunction94(6, -1);
    field_18 = fn_00453c60("AuxControl", 20000, 0);
    field_80 = false;
}

// FUNCTION: STARFLEETOP 0x00436eaf
unsigned tAuxilliaryControlSystem::fn_00436eaf(tSFCStream &s, unsigned int param_2, unsigned int param_3)
{
    if ((param_2 & 0x08) > 0)
    {
        param_2 = vfunction24((int)&s, param_2, param_3);
        // HYPOTHESIS: the first argument is the stream, passed to this class as an int.
        fn_0040eafc((unsigned char*)&field_80, s, param_3, "fIsLosttoAttacker");
    }
    else if ((param_2 & 0x20) > 0)
    {
    }
    else if ((param_2 & 0x80) > 0)
    {
        param_2 = vfunction24((int)&s, param_2, param_3);
    }
    else if ((param_2 & 0x40) > 0)
    {
        param_2 = vfunction24((int)&s, param_2, param_3);
        fn_0040eafc((unsigned char*)&field_80, s, param_3, "fIsLosttoAttacker");
    }
    return param_2;
}
