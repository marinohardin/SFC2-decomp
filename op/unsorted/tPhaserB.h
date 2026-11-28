//	tPhaserB.h: tPhaserB, a weapon system, as its creator and its members here use it.
// Evidence:  class (RTTI; original file unknown).

#ifndef tPhaserB_h
#define tPhaserB_h 1

#include "unsorted/tBaseWeapon.h"

// HYPOTHESIS: tPhaserB (RTTI) derives from tBaseWeapon; this unit's function sits among its
// vtable entries and calls its 0x004e4e50, as tPhaserA's twin at 0x004e492c does.
class tPhaserB : public tBaseWeapon
{
public:
	int fn_004e4e50();
	void fn_004e5022(float param_1);
};

#endif	// tPhaserB_h
