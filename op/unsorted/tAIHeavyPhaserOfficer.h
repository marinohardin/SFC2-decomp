//	tAIHeavyPhaserOfficer.h: tAIHeavyPhaserOfficer, the AI officer that fires a ship's heavy phasers.
// Evidence:  class (RTTI; original file unknown). Size 0x400 (0x00518745 allocates it).

#ifndef tAIHeavyPhaserOfficer_h
#define tAIHeavyPhaserOfficer_h 1

#include "unsorted/tAIWeaponOfficer.h"

// HYPOTHESIS: the base is tAIWeaponOfficer, from slot 18's call to its version; only the
// override 0x00512711 needs is declared.
class tAIHeavyPhaserOfficer : public tAIWeaponOfficer
{
public:
	tAIHeavyPhaserOfficer(int aPowerParam, int aOfficerParam);
	virtual float vfunction18(int8u param_1, tObject_00429103 *param_2, tObject_005142b3_entry *param_3);
};

#endif	// tAIHeavyPhaserOfficer_h
