//	tHellbore.h: tHellbore, the hellbore, a weapon system.
// Evidence:  class (RTTI; original file unknown). Constructor 0x004e0a4f is called from its creators
//            with an allocation of 0x470 bytes.

#ifndef tHellbore_h
#define tHellbore_h 1

#include "unsorted/tBaseWeapon.h"

// HYPOTHESIS: partial class declaration from the creators and vftable.
class tHellbore : public tBaseWeapon
{
public:
	virtual int vfunction136(char param_1);
	// HYPOTHESIS: returns the damage of the shot, as tHeavyPhotonTube's 0x004e0586.
	int fn_004e0ea5();
	// HYPOTHESIS: called on this with the float returned by fn_004d786e.
	void fn_004e1098(float param_1);
	// HYPOTHESIS: returns the damage for a roll and a range, negated when the roll misses.
	int fn_004e11e4(int roll, float range);
	virtual int vfunction133();
	virtual void vfunction124(int param_1);
	virtual void vfunction148();
	// 0x004e0a4f: (owner, a four-integer value), as tPlasmaLauncher's.
	tHellbore(int param_1, fn_004e1e99_arg* param_2);

	// 0x004e0a0a, vftable offset 0x58.
	virtual unsigned mStreamOutSystemSpecificData(tSFCStream &s, unsigned int aFlags, unsigned int mode);

	// 0x004e0e24, vftable offset 0x100.
	virtual void vfunction65(char param_1);

	// 0x004e0c03, vftable offset 0x1c4.
	virtual float vfunction114(unsigned char param_1, int param_2, int param_3);
	// 0x004e0c8a, vftable offset 0x1d4.
	virtual float vfunction118(unsigned char param_1);

	// 0x004e0b67, vftable offset 0x234.
	virtual float vfunction142(char param_1, unsigned char param_2);
	// 0x004e0bb5, vftable offset 0x238.
	virtual float vfunction143(char param_1, unsigned char param_2);

	// Offsets 0x04 to 0x46f are tBaseWeapon's members.
};

typedef char tHellbore_size_is_0x470[ sizeof( tHellbore ) == 0x470 ? 1 : -1 ];

#endif	// tHellbore_h
