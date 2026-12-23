//	tImpulseEngine.h: tImpulseEngine, one of the systems of tEngineGroupSystem.
// Evidence:  RTTI (base tRepairableShipSystem), vftable 0x0079a774; original file unknown.

#ifndef tImpulseEngine_h
#define tImpulseEngine_h 1

#include "unsorted/tIndividualShipSystem.h"

class tImpulseEngine : public tRepairableShipSystem
{
public:
    // HYPOTHESIS: the argument names and types, as in tDamageControlSystem.
    tImpulseEngine(int param_1, int param_2, int* param_3, int param_4);
};

#endif	// tImpulseEngine_h
