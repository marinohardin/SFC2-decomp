//	tAIMaulerOfficer.h: tAIMaulerOfficer, the AI officer that fires a ship's maulers.
// Evidence:  class (RTTI: tAIWeaponOfficer; original file unknown). vftables 0x007af954 and
//            0x007af964; size 0x400 (0x0051874f allocates it); constructor 0x00512a03.

#ifndef tAIMaulerOfficer_h
#define tAIMaulerOfficer_h 1

#include "unsorted/tAIWeaponOfficer.h"

// The overrides follow tAIWeaponOfficer's names for the same slots.
class tAIMaulerOfficer : public tAIWeaponOfficer
{
public:
	// HYPOTHESIS: passes both arguments and the type 0x20 to tAIWeaponOfficer's 0x00513d82.
	tAIMaulerOfficer(int aPowerParam, int aOfficerParam);

	// HYPOTHESIS: slot 6 (0x00512a28): 0 when the target at +0x30 is gone or fails
	// 0x00419c87, else tAIWeaponOfficer's.
	int vfunction6_for_tAIOfficer(int *param_1, char param_2, int param_3);
	// HYPOTHESIS: slot 10 (0x00512b2c): whether 0x00512b45 returns a non-zero value.
	bool vfunction10_for_tAIOfficer(int *param_1);
	// HYPOTHESIS: a member, as the code at 0x00512b45 reads through ecx; what its float
	// means is not known.
	float fn_00512b45();
	virtual float vfunction18(int8u param_1, tObject_00429103 *param_2, tObject_005142b3_entry *param_3);	// 0x00512a62
};

typedef char tAIMaulerOfficer_size_check[ sizeof( tAIMaulerOfficer ) == 0x400 ? 1 : -1 ];

#endif	// tAIMaulerOfficer_h
