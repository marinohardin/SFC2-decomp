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
	virtual float vfunction74(float param_1, float param_2);
	// HYPOTHESIS: 0x004eb095 examines the per-entry state on this object.
	void fn_004eb095();
	virtual int vfunction136(char param_1);
	// HYPOTHESIS: called on this with the float returned by fn_004d786e.
	void fn_004eafa6(float param_1);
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
	// HYPOTHESIS: 0x004ea6e2 initializes six entries at each of four offsets.
	// The last two double stores overlap the byte and integer stores.
	char pad14c[0x471 - 0x14c];
	char field_471[6];
	char pad477;
	union
	{
		double field_478[6];
		struct { char pad478[0x20]; char field_498[6]; } flags;
		struct { char pad478[0x24]; int field_49c[6]; } values;
	};
	char pad4b8[0x4c0 - 0x4b8];
};

typedef char tPPD_size_is_0x4c0[ sizeof( tPPD ) == 0x4c0 ? 1 : -1 ];

#endif	// tPPD_h
