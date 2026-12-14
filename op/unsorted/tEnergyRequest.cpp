//	tEnergyRequest.cpp: tEnergyRequest, a request for energy.
// Evidence:  class (RTTI; original file unknown)

#include "unsorted/tEnergyRequest.h"
// The class is in unsorted/tEnergyRequest.h; empty lines keep the line numbers.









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
