//	tAIPhotonOfficer.h: tAIPhotonOfficer, the AI officer that fires a ship's photon torpedoes.
// Evidence:  class (RTTI: tAIWeaponOfficer; original file unknown). Constructor 0x00512e96.

#ifndef tAIPhotonOfficer_h
#define tAIPhotonOfficer_h 1

#include "unsorted/tAIWeaponOfficer.h"

class tAIPhotonOfficer : public tAIWeaponOfficer
{
public:
	tAIPhotonOfficer(int aPowerParam, int aOfficerParam);

	// HYPOTHESIS: slot 12 (0x00512fdd): picks the byte at +0xc of each weapon entry and the
	// entry's byte at +0x13 of the object at 0x188 the selector picks.
	virtual void vfunction12(int *param_1, int param_2);
	// HYPOTHESIS: a test on slot 12's second argument, from 0x00512fdd only.
	bool fn_005131d6(int param_1);
	// HYPOTHESIS: slot 18 (0x00513249): the base's value less the weapon's from slot 120.
	virtual float vfunction18(int8u param_1, tObject_00429103 *param_2, tObject_005142b3_entry *param_3);

	char field_0x400[0x4];          // +0x400, HYPOTHESIS: not touched by the constructor
	// HYPOTHESIS: one value per weapon entry, as the constructor clears one per entry; the
	// length fills the 0x468 bytes 0x00518745 allocates, and is that of the ship's weapon list.
	float field_0x404[25];          // +0x404
};

typedef char tAIPhotonOfficer_size_check[ sizeof( tAIPhotonOfficer ) == 0x468 ? 1 : -1 ];

#endif	// tAIPhotonOfficer_h
