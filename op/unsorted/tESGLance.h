//	tESGLance.h: tESGLance, a weapon system, as its creator and its members here use it.
// Evidence:  class (RTTI; original file unknown).

#ifndef tESGLance_h
#define tESGLance_h 1

#include "unsorted/tBaseWeapon.h"

// HYPOTHESIS: tESGLance (RTTI) derives from tBaseWeapon; this unit's function sits among its
// vtable entries and calls its 0x004de01f.
class tESGLance : public tBaseWeapon
{
public:
	int fn_004de01f();
	void fn_004de035(float param_1);
};

#endif	// tESGLance_h
