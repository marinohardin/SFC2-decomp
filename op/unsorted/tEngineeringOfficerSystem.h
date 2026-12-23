//	tEngineeringOfficerSystem.h: tEngineeringOfficerSystem, the engineering officer's station.
// Evidence:  RTTI (base tOfficerSystem); original file unknown.

#ifndef tEngineeringOfficerSystem_h
#define tEngineeringOfficerSystem_h 1

#include "unsorted/tOfficerSystem.h"

// HYPOTHESIS: only what 0x004d52b3 needs; the overrides (slot 38 is 0x0043b534) and the members
// from +0xb0 on are not declared here.
class tEngineeringOfficerSystem : public tOfficerSystem
{
public:
    // HYPOTHESIS: the symbol table gives 0x0043b86a no class. It lies between this class's
    // functions and tHelmOfficerSystem's, and tVariableBtn::vfunction53 (0x004d52b3) calls it on
    // the officer slot 76 of the ship's systems returns, with the button's system.
    void fn_0043b86a(tIndividualShipSystem *system);
};

#endif	// tEngineeringOfficerSystem_h
