//	tHeavyPhotonTube.h: tHeavyPhotonTube, a heavy photon tube, a weapon system, as its creator uses it.
// Evidence:  class (RTTI; original file unknown). Constructor 0x004dffc4 is called from its creators
//            with an allocation of 0x478 bytes.

#ifndef tHeavyPhotonTube_h
#define tHeavyPhotonTube_h 1

#include "unsorted/tBaseWeapon.h"

// HYPOTHESIS: only what the creators use is declared; the slots they call are tBaseWeapon's.
class tHeavyPhotonTube : public tBaseWeapon
{
public:
	virtual int vfunction136(char param_1);
	// HYPOTHESIS: returns the damage of the shot, as tDisruptorTube's 0x004da331.
	int fn_004e0586();
	// HYPOTHESIS: the damage for a step and a range, as tPhaserXBank's 0x004e5c2f.
	int fn_004e0819(int step, int range);
	// HYPOTHESIS: called on this with the float returned by fn_004d786e.
	void fn_004e06cc(float param_1);
	virtual float vfunction116(unsigned char param_1);
	virtual void vfunction148();
	// 0x004dffc4: (owner, a four-integer value), as tPlasmaLauncher's.
	tHeavyPhotonTube(int param_1, fn_004e1e99_arg* param_2);

	virtual unsigned mStreamOutSystemSpecificData(tSFCStream &s, unsigned int aFlags, unsigned int mode);
	virtual void vfunction65(char param_1);
	virtual float vfunction114(unsigned char param_1, int param_2, int param_3);
	virtual float vfunction118(unsigned char param_1);
	virtual float vfunction119();
	virtual float vfunction120(unsigned char param_1);
	virtual void vfunction124(int param_1);
	virtual int vfunction133();
	virtual float vfunction142(char param_1, unsigned char param_2);
	virtual float vfunction143(char param_1, unsigned char param_2);

	// Offsets 0x04 to 0x46f are tBaseWeapon's members.
	// HYPOTHESIS: the highest argument vfunction120 gives a non-zero value for.
	unsigned char field_470;
	char pad471[0x478 - 0x471];
};

typedef char tHeavyPhotonTube_size_is_0x478[ sizeof( tHeavyPhotonTube ) == 0x478 ? 1 : -1 ];

#endif	// tHeavyPhotonTube_h
