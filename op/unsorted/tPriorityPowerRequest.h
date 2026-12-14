//	tPriorityPowerRequest.h: tPriorityPowerRequest, a request for power with a priority.
// Evidence:  class (RTTI; original file unknown)

#ifndef tPriorityPowerRequest_h
#define tPriorityPowerRequest_h 1

#include "unsorted/tEnergyRequest.h"
#include "unsorted/tObject_005237dc.h"

// Derives from tEnergyRequest (RTTI; the constructor 0x00524112 calls tEnergyRequest's
// 0x005240ec). The constructor stores its argument at +0x8 and calls that object's 0x005238aa
// with itself, keeping the result at +0xc. The vftable 0x007b0280 keeps tEnergyRequest's two
// slots and adds a third that is _purecall (0x00737f86): it is pure here. Size 0x10 (RTTI's
// estimate; tAIWeaponOfficer's own fields start 0x10 bytes after this base).
// HYPOTHESIS: the constructor's parameter type: its one caller, tAIWeaponOfficer's constructor,
// passes an int; the body uses it as the tObject_005237dc at +0x8.
class tPriorityPowerRequest : public tEnergyRequest
{
public:
	tPriorityPowerRequest(int aParam);
	// HYPOTHESIS: slot 3 (offset 0x8) takes the selector and the integer 0x005146f0 was given
	// and the value of 0x00524109; the float it returns is not used there.
	// The name says which class's slot it is, as tAIOfficer has a slot 3 of its own.
	virtual float vfunction3_for_tPriorityPowerRequest(int *param_1, int param_2,
		float param_3) = 0;
	// HYPOTHESIS: returns a float; called by 0x005146f0 only so far. Takes the requested amount
	// (field_0x4) and clears it.
	float fn_00524109();

	// From 0x005147ab and the constructor: the power object; its 0x005238d7 is called with the
	// integer at +0xc, which its 0x005238aa returned.
	tObject_005237dc *field_0x8;  // +0x08
	int field_0xc;                // +0x0c
};

typedef char tPriorityPowerRequest_size_is_0x10[sizeof(tPriorityPowerRequest) == 0x10 ? 1 : -1];

#endif	// tPriorityPowerRequest_h
