//	tAIPlasmaOfficer.h: tAIPlasmaOfficer, the AI officer that fires a ship's plasma torpedoes.
// Evidence:  class (RTTI: tAIWeaponOfficer; original file unknown). vftables 0x007afaa4 and
//            0x007afab4; constructor 0x005132df. Size 0x43c (0x00518745
//            allocates it).

#ifndef tAIPlasmaOfficer_h
#define tAIPlasmaOfficer_h 1

#include "unsorted/tAIWeaponOfficer.h"

// The overrides follow tAIWeaponOfficer's names for the same slots.
class tAIPlasmaOfficer : public tAIWeaponOfficer
{
public:
	// HYPOTHESIS: the two arguments of the other weapon officers' constructors.
	tAIPlasmaOfficer(int aPowerParam, int aOfficerParam);

	// HYPOTHESIS: slot 2 (0x00513712): while the ship's slot 142 (0x238) is false and its
	// slot 58 (0xe8) is negative, calls slot 3 of the power request with 0x00524109's value.
	void vfunction2_for_tAIOfficer(int *param_1, int param_2);
	int vfunction6_for_tAIOfficer(int *param_1, char param_2, int param_3);	// 0x005135af
	// HYPOTHESIS: slot 12 (0x00513782): copies the byte at +0x8 of each weapon entry to +0xc
	// and to the entry's byte at +0x13 of the object at 0x188 the selector picks.
	virtual void vfunction12(int *param_1, int param_2);
	virtual float vfunction18(int8u param_1, tObject_00429103 *param_2, tObject_005142b3_entry *param_3);	// 0x005138bf
	virtual float vfunction3_for_tPriorityPowerRequest(int *param_1, int param_2, float param_3);	// 0x005137c5

	// HYPOTHESIS: one value per weapon entry; slot 18 (0x005138bf) reads each as a float.
	float field_0x400[15];          // +0x400
};

typedef char tAIPlasmaOfficer_size_check[ sizeof( tAIPlasmaOfficer ) == 0x43c ? 1 : -1 ];

#endif	// tAIPlasmaOfficer_h
