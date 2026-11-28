//	tTRBeam.h: tTRBeam, a weapon system, as its creator and its members here use it.
// Evidence:  class (RTTI; original file unknown).

#ifndef tTRBeam_h
#define tTRBeam_h 1

#include "unsorted/tBaseWeapon.h"

// HYPOTHESIS: tTRBeam (RTTI) derives from tBaseWeapon; this unit's function sits among its
// vtable entries and calls its 0x004eb5a7, as tPhaserA's twin at 0x004e492c does.
class tTRBeam : public tBaseWeapon
{
public:
	int fn_004eb5a7();
	void fn_004eb7f9(float param_1);
};

#endif	// tTRBeam_h
