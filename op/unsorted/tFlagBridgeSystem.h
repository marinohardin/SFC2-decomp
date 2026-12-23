//	tFlagBridgeSystem.h: tFlagBridgeSystem, the ship's flag bridge (a repairable ship system).
// Evidence:  RTTI (class tFlagBridgeSystem), vftable 0x007998d0; original file unknown.

#ifndef tFlagBridgeSystem_h
#define tFlagBridgeSystem_h 1

#include "unsorted/tIndividualShipSystem.h"

// HYPOTHESIS: the layout follows tBridgeSystem's; only the constructor's accesses are known.
class tFlagBridgeSystem : public tRepairableShipSystem
{
public:
    tFlagBridgeSystem(int param_1, int param_2, int* param_3, int param_4);

    // HYPOTHESIS: a flag, as tBridgeSystem's field at the same offset; the constructor clears it.
    bool field_80;
};

#endif	// tFlagBridgeSystem_h
