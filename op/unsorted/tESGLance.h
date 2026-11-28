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
	// 0x004ddddd: (owner, a four-integer value), as tPlasmaLauncher's.
	tESGLance(int param_1, fn_004e1e99_arg* param_2);

	int fn_004de01f();
	void fn_004de035(float param_1);
	// Offsets 0x04 to 0x14b are tBaseWeapon's members.
	char pad14c[0x470 - 0x14c];
};

typedef char tESGLance_size_is_0x470[ sizeof( tESGLance ) == 0x470 ? 1 : -1 ];

#endif	// tESGLance_h
