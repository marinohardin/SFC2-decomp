//	tEnergyRequest.cpp: tEnergyRequest, a request for energy.
// Evidence:  class (RTTI; original file unknown)

// HYPOTHESIS: only the vtable pointer and the float at +0x4 are known, from the constructor.
// The virtuals other than the first are not declared yet.
class tEnergyRequest
{
public:
	tEnergyRequest();
	virtual void vfunction1();

	float field_0x4;              // +0x04
};

// FUNCTION: STARFLEETOP 0x005240ec
tEnergyRequest::tEnergyRequest()
{
	field_0x4 = 0.0f;
}
