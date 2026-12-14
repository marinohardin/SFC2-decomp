//	tEnergyRequest.h: tEnergyRequest, a request for energy.
// Evidence:  class (RTTI: no base; tPriorityPowerRequest and tExtraEnergyRequest derive from it;
//            original file unknown)

#ifndef tEnergyRequest_h
#define tEnergyRequest_h 1

// The constructor 0x005240ec sets the vftable 0x007b0274 and zeroes the float at +0x4. The
// vftable has two slots and no destructor: 0x005240fa adds its argument to the float and returns
// false; slot 2 is an empty body (0x004bd431). Size 8 (RTTI's estimate).
class tEnergyRequest
{
public:
	tEnergyRequest();
	virtual bool fn_005240fa(float amount);   // HYPOTHESIS: return and parameter types
	virtual void vfunction2();                // HYPOTHESIS: no arguments (a bare `ret`)

	float field_0x4;              // +0x04
};

typedef char tEnergyRequest_size_is_0x8[sizeof(tEnergyRequest) == 0x8 ? 1 : -1];

#endif	// tEnergyRequest_h
