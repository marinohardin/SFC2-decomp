//	tHeavyDisruptorTube.h: tHeavyDisruptorTube, a heavy disruptor tube, a weapon system, as its creator uses it.
// Evidence:  class (RTTI; original file unknown). Constructor 0x004df63f is called from its creators
//            with an allocation of 0x478 bytes.

#ifndef tHeavyDisruptorTube_h
#define tHeavyDisruptorTube_h 1

#include "unsorted/tBaseWeapon.h"

// HYPOTHESIS: partial class layout recovered from the creator and vftable.
class tHeavyDisruptorTube : public tBaseWeapon
{
public:
	virtual int vfunction133();
	virtual void vfunction124(int param_1);
	virtual void vfunction148();
	// 0x004df63f: (owner, a four-integer value), as tPlasmaLauncher's.
	tHeavyDisruptorTube(int param_1, fn_004e1e99_arg* param_2);

	virtual unsigned mStreamOutSystemSpecificData(tSFCStream &s, unsigned int aFlags, unsigned int mode);

	// 0x004df817, vftable offset 0x100.
	virtual void vfunction65(char param_1);
	// 0x004df961, vftable offset 0x1c4.
	virtual float vfunction114(unsigned char param_1, int param_2, int param_3);
	// 0x004df9d6, vftable offset 0x1cc.
	virtual float vfunction116(unsigned char param_1);
	// 0x004dfa17, vftable offset 0x1d4.
	virtual float vfunction118(unsigned char param_1);
	// 0x004df7ca, vftable offset 0x1d8.
	virtual float vfunction119();

	// 0x004dfbf9, vftable offset 0x1dc.
	virtual float vfunction120(unsigned char param_1);

	// HYPOTHESIS: returns the damage of a shot, as tFusionCannon's 0x004def3d does.
	int fn_004dfa58();
	// 0x004dfd58, vftable offset 0x21c.
	virtual int vfunction136(char param_1);
	// HYPOTHESIS: called on this with the float returned by fn_004d786e.
	void fn_004dfc16(float param_1);

	// 0x004df88b, vftable offset 0x234.
	virtual float vfunction142(char param_1, unsigned char param_2);
	// 0x004df8e4, vftable offset 0x238.
	virtual float vfunction143(char param_1, unsigned char param_2);

	// Offsets 0x04 to 0x46f are tBaseWeapon's members.
	// HYPOTHESIS: inclusive upper bound for vfunction120's argument.
	unsigned char field_470;
	char pad471[0x478 - 0x471];
};

typedef char tHeavyDisruptorTube_size_is_0x478[ sizeof( tHeavyDisruptorTube ) == 0x478 ? 1 : -1 ];

#endif	// tHeavyDisruptorTube_h
