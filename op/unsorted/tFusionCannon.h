//	tFusionCannon.h: tFusionCannon, the fusion cannon, a weapon system, as its creator uses it.
// Evidence:  class (RTTI; original file unknown). Constructor 0x004de348 is called from its creators
//            with an allocation of 0x480 bytes.

#ifndef tFusionCannon_h
#define tFusionCannon_h 1

#include "unsorted/tBaseWeapon.h"

// HYPOTHESIS: only what the creators use is declared; the slots they call are tBaseWeapon's.
class tFusionCannon : public tBaseWeapon
{
public:
	// 0x004de348: (owner, a four-integer value), as tPlasmaLauncher's.
	tFusionCannon(int param_1, fn_004e1e99_arg* param_2);
	virtual unsigned mStreamOutSystemSpecificData(tSFCStream &s, unsigned int aFlags, unsigned int mode);
	virtual void vfunction65(char param_1);
	virtual float vfunction74(float param_1, float param_2);
	// HYPOTHESIS: 0x004ded9e is the body the vftable holds in slot 74 and 0x004de9a3, claimed as
	// vfunction74, is the plain member it calls; the two names want exchanging.
	float fn_004ded9e(float param_1, float param_2);
	virtual void vfunction103();
	virtual float vfunction114(unsigned char param_1, int param_2, int param_3);
	virtual float vfunction116(unsigned char param_1);
	virtual float vfunction118(unsigned char param_1);
	virtual void vfunction124(int param_1);
	virtual int vfunction133();
	virtual bool vfunction134();
	virtual float vfunction135(unsigned char param_1);
	virtual int vfunction136(char param_1);
	// HYPOTHESIS: returns the damage of a shot, as tTRBeam's 0x004eb5a7 does.
	int fn_004def3d();
	// HYPOTHESIS: the damage for a step and a range, as tPhaserXBank's 0x004e5c2f.
	int fn_004df26c(int param_1, float param_2);
	// HYPOTHESIS: called on this with the float returned by fn_004d786e.
	void fn_004df0c2(float param_1);
	virtual float vfunction142(char param_1, unsigned char param_2);
	virtual float vfunction143(char param_1, unsigned char param_2);
	virtual int vfunction146();
	virtual void vfunction148();

	// Offsets 0x04 to 0x46f are tBaseWeapon's members.
	// HYPOTHESIS: four percentages, one per bank index vfunction135 takes.
	float field_470[4];
};

typedef char tFusionCannon_size_is_0x480[ sizeof( tFusionCannon ) == 0x480 ? 1 : -1 ];

#endif	// tFusionCannon_h
