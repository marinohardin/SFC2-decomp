//	tCargoSystem.h: tCargoSystem, the ship's cargo (a repairable ship system).
// Evidence:  class (constructor 0x00439bb1; original file unknown)

#ifndef tCargoSystem_h
#define tCargoSystem_h 1

#include "unsorted/tIndividualShipSystem.h"

// HYPOTHESIS: the ship's cargo (vftable 0x0079ac0c), its constructor's parameters those of the
// other repairable systems.
class tCargoSystem : public tRepairableShipSystem
{
public:
    tCargoSystem(int param_1, int param_2, int* param_3, int param_4);
};

#endif	// tCargoSystem_h
