//	taiTRBeamOfficer.h: taiTRBeamOfficer, the weapon officer of the TR beams.
// Evidence:  class (RTTI: base tAIWeaponOfficer, vftable for tPriorityPowerRequest 0x007afb94;
//            original file unknown)

#ifndef taiTRBeamOfficer_h
#define taiTRBeamOfficer_h 1

#include "unsorted/tAIWeaponOfficer.h"

// The constructor 0x00513cb0 passes its two arguments and the weapon types 0x21 to 0x22 to
// tAIWeaponOfficer's range constructor (0x00513eac) and stores its two vftables; it adds no
// member. Its deleting destructor is 0x00511b7c.
class taiTRBeamOfficer : public tAIWeaponOfficer
{
public:
	virtual ~taiTRBeamOfficer();
	taiTRBeamOfficer(int aPowerParam, int aOfficerParam);	// HYPOTHESIS: the argument types, as the base's
};

// HYPOTHESIS: RTTI's estimate (1024 bytes), the same as tAIWeaponOfficer's.
typedef char taiTRBeamOfficer_size_is_0x400[sizeof(taiTRBeamOfficer) == 0x400 ? 1 : -1];

#endif	// taiTRBeamOfficer_h
