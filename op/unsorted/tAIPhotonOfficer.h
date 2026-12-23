//	tAIPhotonOfficer.h: tAIPhotonOfficer, the AI officer that fires a ship's photon torpedoes.
// Evidence:  class (RTTI: tAIWeaponOfficer; original file unknown). Constructor 0x00512e96.

#ifndef tAIPhotonOfficer_h
#define tAIPhotonOfficer_h 1

#include "unsorted/tAIWeaponOfficer.h"

class tAIPhotonOfficer : public tAIWeaponOfficer
{
public:
	tAIPhotonOfficer(int aPowerParam, int aOfficerParam);

	char field_0x400[0x4];          // +0x400, HYPOTHESIS: not touched by the constructor
	// HYPOTHESIS: one value per weapon entry, as the constructor clears one per entry; the
	// length is that of the entry list.
	float field_0x404[15];          // +0x404
};

#endif	// tAIPhotonOfficer_h
