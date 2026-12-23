//	tAIShieldReinforcementOfficer.h: tAIShieldReinforcementOfficer, the AI officer that
//	reinforces shields.
// Evidence:  class (RTTI: bases tAIOfficer and tExtraEnergyRequest; original file unknown)

#ifndef tAIShieldReinforcementOfficer_h
#define tAIShieldReinforcementOfficer_h 1

#include "tAIOfficer.h"
#include "tExtraEnergyRequest.h"

// The constructor 0x0051aa59 builds tAIOfficer, then tExtraEnergyRequest at +0x14, clears the
// member at +0x1c and stores a pointer at +0x20: 0x24 bytes, as tAICaptain's constructor
// allocates. Those two members are not declared yet: declaring them lowers tAICaptain's
// constructor's partial score (10.02% to 9.95%), so tAIShieldReinforcementOfficer.cpp reads
// them by offset and a derived class (tAIDefensiveOfficer) holds their bytes.
class tAIShieldReinforcementOfficer : public tAIOfficer, public tExtraEnergyRequest
{
public:
	tAIShieldReinforcementOfficer(int aShipID);
	virtual ~tAIShieldReinforcementOfficer();
	// HYPOTHESIS: slot 2 (0x0051ab80): calls 0x0051abd6 with the selector while the officer
	// is on (+0x8), the target exists and lies within the range at +0xc.
	virtual void vfunction2(int *param_1, int param_2);
	// HYPOTHESIS: slot 3 (0x0051ab06): whether the ship has the system at slot 93 (0x174) of
	// its object at 0xad4.
	virtual bool vfunction3();
	virtual bool fn_005240fa(float amount);
	// tEnergyRequest's slot 2 (0x0051ace0): spends the granted power on the shields chosen.
	virtual void vfunction2();
	virtual float vfunction3_for_tExtraEnergyRequest();
	virtual float vfunction4_for_tExtraEnergyRequest();
	virtual float vfunction6_for_tExtraEnergyRequest();
	void fn_0051abd6(int *param_1);
	// A member: 0x0051abd6 loads the officer into ecx before each call, though the body does not use it.
	long fn_0051ac5b(long facing);
};

// The declared part only (tAIOfficer and tExtraEnergyRequest); the object is 0x24 bytes.
typedef char tAIShieldReinforcementOfficer_size_is_0x1c[sizeof(tAIShieldReinforcementOfficer) == 0x1c ? 1 : -1];

#endif	// tAIShieldReinforcementOfficer_h
