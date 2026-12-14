//	tExtraEnergyRequest.h: tExtraEnergyRequest, a request for extra energy.
// Evidence:  class (RTTI: derives from tEnergyRequest; the second base of the officers that ask
//            for extra energy; original file unknown)

#ifndef tExtraEnergyRequest_h
#define tExtraEnergyRequest_h 1

#include "tEnergyRequest.h"

// HYPOTHESIS: the second base of the officers that ask for extra energy (RTTI); only its position in each officer is known, from the pointers tAICaptain's constructor hands to its power object.
class tExtraEnergyRequest : public tEnergyRequest
{
public:
	// HYPOTHESIS: the return types of slots 3 to 6; only slot 6 is evidenced (0x005159ba).
	virtual float vfunction3_for_tExtraEnergyRequest();
	virtual float vfunction4_for_tExtraEnergyRequest();
	virtual float vfunction5_for_tExtraEnergyRequest();
	virtual float vfunction6_for_tExtraEnergyRequest();
};

typedef char tExtraEnergyRequest_size_is_0x8[sizeof(tExtraEnergyRequest) == 0x8 ? 1 : -1];

#endif	// tExtraEnergyRequest_h
