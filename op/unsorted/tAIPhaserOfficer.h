//	tAIPhaserOfficer.h: tAIPhaserOfficer, the ship captain's phaser officer.
// Evidence:  class (RTTI; original file unknown). Size 0x420 (0x00518745 allocates it).

#ifndef tAIPhaserOfficer_h
#define tAIPhaserOfficer_h 1

#include "unsorted/tAIWeaponOfficer.h"

// HYPOTHESIS: the base is inferred from the offsets 0x00512c58 and 0x00512c83 read only.
class tAIPhaserOfficer : public tAIWeaponOfficer
{
public:
	tAIPhaserOfficer(int aPowerParam, int aOfficerParam);
	// HYPOTHESIS: slot 2 of tAIOfficer: asks for the power again and hands the selected
	// object's share to the ship's systems.
	void fn_00512bfe(int *param_1, int param_2);
	virtual void vfunction13(int *param_1, int param_2);
	virtual float vfunction3_for_tPriorityPowerRequest(int *param_1, int param_2, float param_3);
	// HYPOTHESIS: a member; returns a float that its callers discard.
	float fn_00512d7e();
	// HYPOTHESIS: flags the entries whose weapon has the value 0xe at 0xf8; both arguments unused.
	void fn_00512e34(int *param_1, int param_2);
	// MATCH-ONLY: an inline store that takes the double by value; the original reads the clock
	// again for the store, which a plain assignment does not give. Its real form is not known.
	void set_0x404(double aTime) { field_0x404 = (float)aTime; }

	float field_0x400;              // +0x400
	float field_0x404;              // +0x404
	float field_0x408[4];           // +0x408
	float field_0x418;              // +0x418
	float field_0x41c;              // +0x41c
};

typedef char tAIPhaserOfficer_size_check[ sizeof( tAIPhaserOfficer ) == 0x420 ? 1 : -1 ];

#endif	// tAIPhaserOfficer_h
