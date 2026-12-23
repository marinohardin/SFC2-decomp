// tBarracksSystem: the ship's barracks (a repairable ship system).
// Original file unknown; class layout reconstructed from the constructor only.

#ifndef tBarracksSystem_h
#define tBarracksSystem_h 1

#include "unsorted/tIndividualShipSystem.h"

class tBarracksSystem : public tRepairableShipSystem
{
public:
    // HYPOTHESIS: as tLabSystem's; the body stores the first argument at +0x2c and the second
    // at +0x28, and reads two ints at +4 and +8 of the third; the fourth is unused.
    tBarracksSystem(int param_1, int param_2, int* param_3, int param_4);
};

#endif // tBarracksSystem_h
