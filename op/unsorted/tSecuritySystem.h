//	tSecuritySystem.h: tSecuritySystem, the ship's security (a repairable ship system).
// Evidence:  class (constructor 0x004495fb; original file unknown)

#ifndef tSecuritySystem_h
#define tSecuritySystem_h 1

#include "unsorted/tIndividualShipSystem.h"

// HYPOTHESIS: aRecord's type is not known; the constructor reads two levels from it, its second
// and third integers.
class tSecuritySystem : public tRepairableShipSystem
{
public:
    tSecuritySystem(fn_owner_type* aOwner, int aParent, const int* aRecord, int aUnused);
};

#endif	// tSecuritySystem_h
