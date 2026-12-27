//	tPlasmaDRackTube.h: tPlasmaDRackTube, the plasma-D rack, a weapon system.
// Evidence:  class (RTTI; original file unknown). Its constructor 0x004e9aff calls tBaseWeapon's
//            (0x004d70eb) and stores no vftable but its own, so it derives from tBaseWeapon, as
//            tAntiDroneRack does; its creator allocates 0x4b0 bytes.

#ifndef tPlasmaDRackTube_h
#define tPlasmaDRackTube_h 1

#include "unsorted/tBaseWeapon.h"

class tPlasmaDRackTube : public tBaseWeapon
{
public:
	// 0x004e9aff: (owner, a four-integer value), as tAntiDroneRack's.
	tPlasmaDRackTube(int param_1, fn_004e1e99_arg* param_2);
	virtual unsigned mStreamOutSystemSpecificData(tSFCStream &s, unsigned int aFlags, unsigned int mode);
	virtual void vfunction39(float param_1);	// 0x004e9ecb
	virtual float vfunction79();
	virtual void vfunction100();
	virtual void vfunction102();
	virtual void vfunction105(int param_1);
	virtual float vfunction114(unsigned char param_1, int param_2, int param_3);
	virtual float vfunction118(unsigned char param_1);
	virtual bool vfunction134();
	virtual int vfunction136(char param_1);
	virtual void vfunction148();
	void fn_004ea379(int param_1, int param_2);

	// Offsets 0x04 to 0x46f are tBaseWeapon's members.
	// HYPOTHESIS: +0x470, +0x478 and +0x47c are the ints fNumberOfRacks, fNumberLoaded and
	// fReloads of the stream function, +0x480 and +0x484 its floats fTurnTimeLeftForReload and
	// fDefaultTurnTimeForReload, and +0x490 is a float vfunction100 copies to field_488. They
	// keep this form because the class's other unit reaches them through these members.
	bool field_470;
	char pad471[0x488 - 0x471];
	float field_488;
	float field_48c;
	char pad490[0x494 - 0x490];
	// Streamed as fCapacity.
	long field_494;
	// Streamed as fReloadMultiple.
	unsigned char field_498;
	unsigned char field_499;
	char pad49a[0x4a0 - 0x49a];
	double field_4a0;
	unsigned char field_4a8;
	char pad4a9[0x4b0 - 0x4a9];
};

typedef char tPlasmaDRackTube_size_is_0x4b0[ sizeof( tPlasmaDRackTube ) == 0x4b0 ? 1 : -1 ];

#endif	// tPlasmaDRackTube_h
