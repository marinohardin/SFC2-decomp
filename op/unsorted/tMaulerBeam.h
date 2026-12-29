//	tMaulerBeam.h: tMaulerBeam, the mauler beam, a weapon system, as its creator uses it.
// Evidence:  class (RTTI; original file unknown). Constructor 0x004e1591 is called from its creators
//            with an allocation of 0x478 bytes.

#ifndef tMaulerBeam_h
#define tMaulerBeam_h 1

#include "unsorted/tBaseWeapon.h"

// Evidence: the constructor at 0x004e1591 installs the vtable at 0x007a7d3c.
class tMaulerBeam : public tBaseWeapon
{
public:
	virtual void vfunction39(float param_1);
	virtual bool vfunction134();
	// HYPOTHESIS: called on this with no arguments and a floating-point result.
	float fn_004e171a();
	virtual int vfunction133();
	virtual void vfunction148();
	// 0x004e1591: (owner, a four-integer value), as tPlasmaLauncher's.
	tMaulerBeam(int param_1, fn_004e1e99_arg* param_2);

	virtual void vfunction65(char);

	virtual unsigned mStreamOutSystemSpecificData(tSFCStream &s, unsigned int aFlags, unsigned int mode);

	virtual float vfunction143(char, unsigned char);

	virtual float vfunction142(char, unsigned char);

	virtual float vfunction135(unsigned char);

	// 0x004e1974, vftable offset 0x1d4.
	virtual float vfunction118(unsigned char);
	// 0x004e19ea, vftable offset 0x1c4.
	virtual float vfunction114(unsigned char, int, int);

	virtual int vfunction136(char param_1);
	// HYPOTHESIS: returns the damage of a shot, as tFusionCannon's 0x004def3d does.
	int fn_004e181f();
	// The damage a full shot would do at the target's present range, or 0 without a target.
	int fn_004e1a60();
	// HYPOTHESIS: called on this with the float returned by fn_004d786e.
	void fn_004e1ae2(float param_1);

	// Offsets 0x04 to 0x46f are tBaseWeapon's members.
	float field_470;
	int field_474;
};

typedef char tMaulerBeam_size_is_0x478[ sizeof( tMaulerBeam ) == 0x478 ? 1 : -1 ];

#endif	// tMaulerBeam_h
