//	tPhaserA.h: tPhaserA, a weapon system, as its creator and its members here use it.
// Evidence:  class (RTTI; original file unknown).

#ifndef tPhaserA_h
#define tPhaserA_h 1

#include "unsorted/tBaseWeapon.h"

// HYPOTHESIS: tPhaserA (RTTI) derives from tBaseWeapon; this unit's function sits among its
// vtable entries and calls its 0x004e475a, as tESGLance's twin at 0x004de035 does.
class tPhaserA : public tBaseWeapon
{
public:
	int fn_004e475a();
	void fn_004e492c(float param_1);
};

#endif	// tPhaserA_h
