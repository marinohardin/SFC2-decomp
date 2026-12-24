//	tDisruptorTube.h: tDisruptorTube, a disruptor tube, a weapon system, as its creator uses it.
// Evidence:  class (RTTI; original file unknown). Constructor 0x004d9b1e is called from its creators
//            with an allocation of 0x478 bytes.

#ifndef tDisruptorTube_h
#define tDisruptorTube_h 1

#include "unsorted/tBaseWeapon.h"

// HYPOTHESIS: partial class layout recovered from the creators and vftable.
class tDisruptorTube : public tBaseWeapon
{
public:
	virtual int vfunction136(char param_1);
	// HYPOTHESIS: returns the damage of a shot, zero for a miss; 0x004da4b6 calls it on this.
	int fn_004da331();
	// HYPOTHESIS: the damage at a range step, as tFusionCannon's 0x004df26c.
	int fn_004da651(int step, float range);
	// HYPOTHESIS: called on this with the float returned by fn_004d786e.
	void fn_004da4b6(float param_1);
	virtual int vfunction133();
	virtual void vfunction124(int param_1);
	virtual void vfunction148();
	// 0x004d9b1e: (owner, a four-integer value), as tPlasmaLauncher's.
	tDisruptorTube(int param_1, fn_004e1e99_arg* param_2);

	virtual unsigned mStreamOutSystemSpecificData(tSFCStream &s, unsigned int aFlags, unsigned int mode);

	// 0x004da20b, vftable offset 0x100.
	virtual void vfunction65(char param_1);
	// 0x004d9ca6, vftable offset 0x1c4.
	virtual float vfunction114(unsigned char param_1, int param_2, int param_3);
	// 0x004d9e47, vftable offset 0x1cc.
	virtual float vfunction116(unsigned char param_1);
	// 0x004d9f6e, vftable offset 0x1d4.
	virtual float vfunction118(unsigned char param_1);
	// 0x004da0ba, vftable offset 0x1d8.
	virtual float vfunction119();
	// 0x004da0c1, vftable offset 0x1dc.
	virtual float vfunction120(unsigned char param_1);
	// 0x004da27f, vftable offset 0x234.
	virtual float vfunction142(char param_1, unsigned char param_2);
	// 0x004da2d8, vftable offset 0x238.
	virtual float vfunction143(char param_1, unsigned char param_2);
	// 0x004d9bf4, vftable offset 0x244.
	virtual int vfunction146();

	// Offsets 0x04 to 0x46f are tBaseWeapon's members.
	// HYPOTHESIS: exclusive upper bound for vfunction120's argument.
	unsigned char field_470;
	char field_471;
	char pad472[0x478 - 0x472];
};

typedef char tDisruptorTube_size_is_0x478[ sizeof( tDisruptorTube ) == 0x478 ? 1 : -1 ];

#endif	// tDisruptorTube_h
