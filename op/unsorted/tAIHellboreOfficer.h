//	tAIHellboreOfficer.h: tAIHellboreOfficer, the AI officer that fires a ship's hellbores.
// Evidence:  class (RTTI; original file unknown). Size 0x400 (0x00518745 allocates it).

#ifndef tAIHellboreOfficer_h
#define tAIHellboreOfficer_h 1

#include "unsorted/tAIWeaponOfficer.h"

// HYPOTHESIS: the base follows from the constructor's call to 0x00513eac; the override is
// tAIDisruptorOfficer's slot 12, at 0x0051285f here.
class tAIHellboreOfficer : public tAIWeaponOfficer
{
public:
	tAIHellboreOfficer(int aPowerParam, int aOfficerParam);
	virtual void vfunction12(int *param_1, int param_2);
};

#endif	// tAIHellboreOfficer_h
