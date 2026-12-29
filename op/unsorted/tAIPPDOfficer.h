//	tAIPPDOfficer.h: tAIPPDOfficer, the AI officer that fires a ship's PPDs.
// Evidence:  class (RTTI; original file unknown). Size 0x400 (0x00518745 allocates it).

#ifndef tAIPPDOfficer_h
#define tAIPPDOfficer_h 1

#include "unsorted/tAIWeaponOfficer.h"

// HYPOTHESIS: the base and the override follow tAIPlasmaOfficer's; only slot 12 is declared here.
class tAIPPDOfficer : public tAIWeaponOfficer
{
public:
	tAIPPDOfficer(int aPowerParam, int aOfficerParam);
	virtual void vfunction12(int *param_1, int param_2);
	// HYPOTHESIS: the override of slot 11: nothing outside the weapon's range band.
	float fn_00513c27(int *param_1, int param_2, tObject_005142b3 *param_3, int param_4);
};

#endif	// tAIPPDOfficer_h
