//	tEnergyRequest.cpp: tEnergyRequest, a request for energy.
// Evidence:  class (RTTI; original file unknown)

// HYPOTHESIS: only the vtable pointer and the float at +0x4 are known, from the constructor.
// The virtuals other than the first are not declared yet.
class tEnergyRequest
{
public:
	tEnergyRequest();
	virtual bool fn_005240fa(float amount);   // HYPOTHESIS: return and parameter types

	float field_0x4;              // +0x04
};

// FUNCTION: STARFLEETOP 0x005240ec
tEnergyRequest::tEnergyRequest()
{
	field_0x4 = 0.0f;
}

// FUNCTION: STARFLEETOP 0x005240fa
bool tEnergyRequest::fn_005240fa(float amount)
{
	field_0x4 += amount;
	return false;
}
