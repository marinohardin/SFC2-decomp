//	tPPD.h: tPPD, the PPD, a weapon system, as its creator uses it.
// Evidence:  class (RTTI; original file unknown). Constructor 0x004ea61c is called from its creators
//            with an allocation of 0x4c0 bytes.

#ifndef tPPD_h
#define tPPD_h 1

#include "unsorted/tBaseWeapon.h"

// HYPOTHESIS: only what the creators use is declared; the slots they call are tBaseWeapon's.
class tPPD : public tBaseWeapon
{
public:
	virtual void vfunction124(int param_1);
	virtual int vfunction133();
	// 0x004ea61c: (owner, a four-integer value), as tPlasmaLauncher's.
	tPPD(int param_1, fn_004e1e99_arg* param_2);

	virtual unsigned mStreamOutSystemSpecificData(tSFCStream &s, unsigned aFlags, unsigned mode);
	virtual void vfunction65(char param_1);
	virtual float vfunction114(unsigned char param_1, int param_2, int param_3);
	virtual float vfunction116(unsigned char param_1);
	virtual float vfunction118(unsigned char param_1);
	virtual float vfunction142(char param_1, unsigned char param_2);
	virtual float vfunction143(char param_1, unsigned char param_2);
	virtual void vfunction148();

	// Offsets 0x04 to 0x14b are tBaseWeapon's members.
	char pad14c[0x4c0 - 0x14c];
};

typedef char tPPD_size_is_0x4c0[ sizeof( tPPD ) == 0x4c0 ? 1 : -1 ];

#endif	// tPPD_h
