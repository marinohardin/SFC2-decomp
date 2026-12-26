//	tAntiDroneRack.h: tAntiDroneRack, an anti-drone rack, a weapon system, as its creator uses it.
// Evidence:  class (RTTI; original file unknown). Constructor 0x004d8c78 is called from its creators
//            with an allocation of 0x4a8 bytes.

#ifndef tAntiDroneRack_h
#define tAntiDroneRack_h 1

#include "unsorted/tBaseWeapon.h"

class tPhysicalEntity;

// Evidence: partial class declaration from the creators and recovered virtual methods.
class tAntiDroneRack : public tBaseWeapon
{
public:
	// 0x004d8c78: (owner, a four-integer value), as tPlasmaLauncher's.
	tAntiDroneRack(int param_1, fn_004e1e99_arg* param_2);

	virtual unsigned mStreamOutSystemSpecificData(tSFCStream &s, unsigned int aFlags, unsigned int mode);
	virtual void vfunction39(float param_1);	// 0x004d91b5
	virtual float vfunction79();
	virtual void vfunction100();
	virtual void vfunction102();
	virtual void vfunction105(int param_1);
	virtual float vfunction114(unsigned char param_1, int param_2, int param_3);
	virtual float vfunction118(unsigned char param_1);
	virtual bool vfunction134();
	virtual float vfunction135(int param_1);
	virtual int vfunction136(char param_1);
	virtual float vfunction142(char param_1, unsigned char param_2);	// 0x004dc7da
	virtual void vfunction148();
	// HYPOTHESIS: a member by neighbourhood; the original name is not known.
	void fn_004d962f(int param_1, tPhysicalEntity *param_2, int param_3);

	// Offsets 0x04 to 0x46f are tBaseWeapon's members.
	long field_470;
	char pad474[0x478 - 0x474];
	long field_478;
	long field_47c;
	float field_480;
	float field_484;
	float field_488;
	float field_48c;
	long field_490;
	unsigned char field_494;
	// The constructor 0x004d8c78 clears the bytes at 0x495 and 0x4a0 and the double at 0x498.
	unsigned char field_495;
	char pad496[0x498 - 0x496];
	double field_498;
	unsigned char field_4a0;
	char pad4a1[0x4a8 - 0x4a1];
};

typedef char tAntiDroneRack_size_is_0x4a8[ sizeof( tAntiDroneRack ) == 0x4a8 ? 1 : -1 ];

#endif	// tAntiDroneRack_h
