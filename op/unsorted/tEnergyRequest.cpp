//	tEnergyRequest.cpp: tEnergyRequest, a request for energy.
// Evidence:  class (RTTI; original file unknown)

#include "unsorted/tEnergyRequest.h"
// The class is in unsorted/tEnergyRequest.h; empty lines keep the line numbers.









#include "unsorted/g_0096d858_Owner.h"

// HYPOTHESIS: a global at 0x0096ea68; its name is not known.
// FUNCTION: STARFLEETOP 0x005240c9
// FUNCTION: STARFLEETOP 0x005240da
g_0096d858_Owner g_0096ea68;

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
