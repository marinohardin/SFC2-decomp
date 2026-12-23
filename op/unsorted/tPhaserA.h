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
	// 0x004e4552: (owner, a four-integer value), as tPlasmaLauncher's.
	tPhaserA(int param_1, fn_004e1e99_arg* param_2);

	int fn_004e475a();
	void fn_004e492c(float param_1);
	virtual unsigned mStreamOutSystemSpecificData(tSFCStream &s, unsigned aFlags, unsigned mode);
	virtual void vfunction65(char param_1);
	virtual float vfunction114(unsigned char param_1, int param_2, int param_3);
	virtual float vfunction118(unsigned char param_1);
	virtual void vfunction124(int param_1);
	virtual int vfunction136(char param_1);
	virtual float vfunction142(char param_1, unsigned char param_2);
	virtual float vfunction143(char param_1, unsigned char param_2);
	virtual void vfunction148();
	// Offsets 0x04 to 0x14b are tBaseWeapon's members.
	char pad14c[0x470 - 0x14c];
};

typedef char tPhaserA_size_is_0x470[ sizeof( tPhaserA ) == 0x470 ? 1 : -1 ];

#endif	// tPhaserA_h
