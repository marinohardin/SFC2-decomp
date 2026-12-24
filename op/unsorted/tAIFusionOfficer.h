//	tAIFusionOfficer.h: tAIFusionOfficer, the AI officer that fires a ship's fusion beams.
// Evidence:  class (RTTI: tAIWeaponOfficer; original file unknown). Constructor 0x0051227f.

#ifndef tAIFusionOfficer_h
#define tAIFusionOfficer_h 1

#include "unsorted/tAIWeaponOfficer.h"

// The overrides follow tAIWeaponOfficer's names for the same slots.
class tAIFusionOfficer : public tAIWeaponOfficer
{
public:
	tAIFusionOfficer(int aPowerParam, int aOfficerParam);
	// HYPOTHESIS: slot 12 (0x00512404): picks 0, 1 or 2 for the byte at +0xc of each weapon entry
	// and for the entry's byte at +0x13 of the object at 0x188 the selector picks.
	virtual void vfunction12(int *param_1, int param_2);
};

#endif	// tAIFusionOfficer_h
