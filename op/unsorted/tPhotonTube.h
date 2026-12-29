//	tPhotonTube.h: tPhotonTube, a photon tube, a weapon system, as its creator uses it.
// Evidence:  class (RTTI; original file unknown). Constructor 0x004e65ea is called from its creators
//            with an allocation of 0x478 bytes.

#ifndef tPhotonTube_h
#define tPhotonTube_h 1

#include "unsorted/tBaseWeapon.h"

// HYPOTHESIS: only what the creators and the unit use is declared; the slots the creators call are
// tBaseWeapon's.
class tPhotonTube : public tBaseWeapon
{
public:
	virtual int vfunction133();
	virtual bool vfunction134();
	virtual int vfunction136(char param_1);
	// HYPOTHESIS: returns the damage of the shot, as tHeavyPhotonTube's 0x004e0586.
	int fn_004e6c3f();
	// HYPOTHESIS: called on this with the float returned by fn_004d786e.
	void fn_004e6dc6(float param_1);
	// HYPOTHESIS: returns the damage for a step and a range, as tHeavyPhotonTube's 0x004e0819.
	int fn_004e6f66(int step, int range);
	virtual void vfunction148();
	// 0x004e65ea: (owner, a four-integer value), as tPlasmaLauncher's.
	tPhotonTube(int param_1, fn_004e1e99_arg* param_2);

	virtual unsigned mStreamOutSystemSpecificData(tSFCStream &s, unsigned int aFlags, unsigned int mode);
	virtual void vfunction65(char param_1);
	virtual float vfunction114(unsigned char param_1, int param_2, int param_3);
	virtual float vfunction116(unsigned char param_1);
	virtual float vfunction118(unsigned char param_1);
	virtual float vfunction119();
	virtual float vfunction120(unsigned char param_1);
	virtual float vfunction142(char param_1, unsigned char param_2);
	virtual float vfunction143(char param_1, unsigned char param_2);

	// Offsets 0x04 to 0x46f are tBaseWeapon's members.
	// HYPOTHESIS: the highest argument vfunction120 gives a non-zero value for.
	unsigned char field_470;
	char pad471[0x478 - 0x471];
};

typedef char tPhotonTube_size_is_0x478[ sizeof( tPhotonTube ) == 0x478 ? 1 : -1 ];

#endif	// tPhotonTube_h
