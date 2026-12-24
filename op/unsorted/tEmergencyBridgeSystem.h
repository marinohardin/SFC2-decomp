//	tEmergencyBridgeSystem.h: tEmergencyBridgeSystem, the ship's emergency bridge (a repairable ship system).
// Evidence:  RTTI (class tEmergencyBridgeSystem), vftable 0x00799a60; original file unknown.

#ifndef tEmergencyBridgeSystem_h
#define tEmergencyBridgeSystem_h 1

#include "unsorted/tIndividualShipSystem.h"

// HYPOTHESIS: the layout follows tBridgeSystem's: the constructor (0x00436cfc) makes the same
// accesses, and tBridgeGroupSystem's (0x00436f3e) allocates 0x88 bytes for it.
class tEmergencyBridgeSystem : public tRepairableShipSystem
{
public:
    tEmergencyBridgeSystem(int param_1, int param_2, int* param_3, int param_4);

    // HYPOTHESIS: a flag, as tBridgeSystem's field at the same offset; the constructor clears it.
    bool field_80;

    // HYPOTHESIS: the class's override of slot 22 (mStreamOutSystemSpecificData), declared
    // non-virtual under its address name.
    unsigned fn_00436d9b(tSFCStream &s, unsigned int param_2, unsigned int param_3);
};

#endif	// tEmergencyBridgeSystem_h
