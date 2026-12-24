//	tAIDisruptorOfficer.h: tAIDisruptorOfficer, the AI officer that fires a ship's disruptors.
// Evidence:  class (RTTI: tAIWeaponOfficer; original file unknown). Constructor 0x005112d7.

#ifndef tAIDisruptorOfficer_h
#define tAIDisruptorOfficer_h 1

#include "unsorted/tAIWeaponOfficer.h"

// The overrides follow tAIWeaponOfficer's names for the same slots.
class tAIDisruptorOfficer : public tAIWeaponOfficer
{
public:
	tAIDisruptorOfficer(int aPowerParam, int aOfficerParam);
	// HYPOTHESIS: slot 12 (0x005113c3): picks 0 or 1 for the byte at +0xc of each weapon entry
	// and for the entry's byte at +0x13 of the object at 0x188 the selector picks.
	virtual void vfunction12(int *param_1, int param_2);
	// HYPOTHESIS: slot 18 (0x00511531): passes a byte to the weapon, then does the base's work.
	virtual float vfunction18(int8u param_1, tObject_00429103 *param_2, tObject_005142b3_entry *param_3);
};

#endif	// tAIDisruptorOfficer_h
