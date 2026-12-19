//	tAIDroneOfficer.h: tAIDroneOfficer, the AI officer that fires a ship's drones.
// Evidence:  class (RTTI: tAIWeaponOfficer; original file unknown). vftables 0x007af684 and
//            0x007af694; size 0x440 (0x0051874f allocates it); constructor 0x005115b9.

#ifndef tAIDroneOfficer_h
#define tAIDroneOfficer_h 1

#include "unsorted/tAIWeaponOfficer.h"

// The overrides follow tAIWeaponOfficer's names for the same slots.
class tAIDroneOfficer : public tAIWeaponOfficer
{
public:
	// HYPOTHESIS: the two arguments 0x0051874f passes.
	tAIDroneOfficer(int aPowerParam, int aOfficerParam);

	void vfunction2_for_tAIOfficer(int *param_1, int param_2);		// 0x00511881
	int vfunction6_for_tAIOfficer(int *param_1, char param_2, int param_3);	// 0x00511643
	// HYPOTHESIS: slot 11 is 0x0051394a, shared with tAIPlasmaOfficer.
	float vfunction11_for_tAIOfficer(int *param_1, int param_2, tObject_005142b3 *param_3, int param_4);
	// HYPOTHESIS: slot 18 (0x00511aaa): with a target at +0x30, asks 0x00528fd1 about the
	// entry's object at +0x400 and returns 0x00429220's value for a result below 0.5.
	virtual float vfunction18(int8u param_1, tObject_00429103 *param_2, tObject_005142b3_entry *param_3);

	// HYPOTHESIS: one value per weapon entry, passed first to 0x00528fd1, which takes a float
	// there; slot 18 (0x00511aaa) loads each entry as a float.
	float field_0x400[15];          // +0x400
	float field_0x43c;                // +0x43c
};

typedef char tAIDroneOfficer_size_check[ sizeof( tAIDroneOfficer ) == 0x440 ? 1 : -1 ];

#endif	// tAIDroneOfficer_h
