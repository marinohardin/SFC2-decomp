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
	// 0x004eb2fd: (owner, a four-integer value), as tPlasmaLauncher's.
	tTRBeam(int param_1, fn_004e1e99_arg* param_2);

	int fn_004eb5a7();
	void fn_004eb7f9(float param_1);
	// Slots 65 and 124, which the constructor calls with 0.
	virtual void vfunction65(char param_1);
	virtual void vfunction124(int param_1);
	virtual unsigned mStreamOutSystemSpecificData(tSFCStream &s, unsigned aFlags, unsigned mode);
	virtual float vfunction114(unsigned char param_1, int param_2, int param_3);
	virtual float vfunction118(unsigned char param_1);
	virtual int vfunction133();
	virtual int vfunction136(char param_1);
	virtual float vfunction142(char param_1, unsigned char param_2);
	virtual float vfunction143(char param_1, unsigned char param_2);
	virtual void vfunction148();
	// Offsets 0x04 to 0x14b are tBaseWeapon's members.
	char pad14c[0x470 - 0x14c];
};

typedef char tTRBeam_size_is_0x470[ sizeof( tTRBeam ) == 0x470 ? 1 : -1 ];

#endif	// tTRBeam_h
