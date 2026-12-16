//	tAIESGLanceOfficer.h: tAIESGLanceOfficer, the weapon officer of the ESG lances.
// Evidence:  class (RTTI: base tAIWeaponOfficer, vftable for tPriorityPowerRequest 0x007af704;
//            original file unknown)

#ifndef tAIESGLanceOfficer_h
#define tAIESGLanceOfficer_h 1

#include "unsorted/tAIWeaponOfficer.h"

// The constructor 0x00511b57 passes its two arguments and the weapon type 0x1f to
// tAIWeaponOfficer's one-type constructor (0x00513d82) and stores its two vftables; it adds no
// member (RTTI's estimate, 1024 bytes, is tAIWeaponOfficer's). Its override of tAIOfficer's slot 5
// (0x005123a2) takes three arguments (an int *, a byte and an int) and calls tAIWeaponOfficer's;
// tAIOfficer declares that slot without arguments, so it is declared as the base declares its own.
class tAIESGLanceOfficer : public tAIWeaponOfficer
{
public:
	tAIESGLanceOfficer(int aPowerParam, int aOfficerParam);	// HYPOTHESIS: the argument types, as the base's
	// HYPOTHESIS: the name is the analysis's.
	int vfunction6_for_tAIOfficer(int *param_1, char param_2, int param_3);
};

// HYPOTHESIS: RTTI's estimate, the same as tAIWeaponOfficer's.
typedef char tAIESGLanceOfficer_size_is_0x400[sizeof(tAIESGLanceOfficer) == 0x400 ? 1 : -1];

#endif	// tAIESGLanceOfficer_h
