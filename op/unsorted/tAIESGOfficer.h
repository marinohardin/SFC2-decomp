//	tAIESGOfficer.h: tAIESGOfficer, the ship captain's ESG officer.
// Evidence:  class (RTTI; original file unknown). Size 0x420 (0x00518745 allocates it).

#ifndef tAIESGOfficer_h
#define tAIESGOfficer_h 1

#include "unsorted/tAIWeaponOfficer.h"

// HYPOTHESIS: derives from tAIWeaponOfficer (0x005120b5 reads its entry count and its four
// objects at 0x188). The meaning of the members from 0x400 on is not known.
class tAIESGOfficer : public tAIWeaponOfficer
{
public:
	tAIESGOfficer(int aPowerParam, int aOfficerParam);
	// HYPOTHESIS: the officer's own form of tAIWeaponOfficer's vfunction2_for_tAIOfficer.
	void fn_00511c45(int *param_1, int param_2);
	virtual void vfunction13(int *param_1, int param_2);
	virtual float vfunction3_for_tPriorityPowerRequest(int *param_1, int param_2, float param_3);
	// HYPOTHESIS: a member; returns a float that its callers discard.
	float fn_00512172();
	// MATCH-ONLY: an inline store that takes the double by value; the original reads the clock
	// again for the store, which a plain assignment does not give. Its real form is not known.
	void set_0x404(double aTime) { field_0x404 = (float)aTime; }
	// HYPOTHESIS: the name is the analysis's slot, as on the other weapon officers.
	int vfunction6_for_tAIOfficer(int *param_1, char param_2, int param_3);

	float field_0x400;              // +0x400
	float field_0x404;              // +0x404, HYPOTHESIS: the time of the last update
	float field_0x408[4];           // +0x408
	float field_0x418;              // +0x418
	float field_0x41c;              // +0x41c
};

typedef char tAIESGOfficer_size_check[ sizeof( tAIESGOfficer ) == 0x420 ? 1 : -1 ];

#endif	// tAIESGOfficer_h
