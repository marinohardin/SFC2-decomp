//	tDroneRack.h: tDroneRack, the drone rack, a weapon system, as its creators use it.
// Evidence:  class (RTTI; original file unknown). vftable 0x007a6a8c; constructor 0x004dacb8
//            calls tBaseWeapon's (0x004d70eb) and is called from the drone rack creators
//            (0x004db88b and its siblings) with an allocation of 0x4c0 bytes.

#ifndef tDroneRack_h
#define tDroneRack_h 1

#include "unsorted/tBaseWeapon.h"

// HYPOTHESIS: a byte per rack, from A on, that the creators copy into field_4b8.
extern const char g_0079e0d0[];

class tDroneRack : public tBaseWeapon
{
public:
	// 0x004dacb8: (owner, a four-integer value), as tPlasmaLauncher's constructor.
	tDroneRack(int param_1, fn_004e1e99_arg* param_2);

	// 0x004db152: called by every creator after it has set field_4b4 and field_4b8.
	void fn_004db152();

	virtual void vfunction65(char param_1);
	virtual float vfunction79();

	virtual void vfunction100();
	virtual void vfunction102();
	virtual float vfunction109();
	virtual float vfunction110();
	virtual float vfunction111();
	virtual float vfunction135(unsigned char param_1);
	virtual void vfunction124(int param_1);
	virtual int vfunction149();

	// Offsets 0x04 to 0x14b are tBaseWeapon's members.
	char pad14c[0x470 - 0x14c];
	unsigned char field_470;
	char pad471[0x474 - 0x471];
	long field_474;
	char pad478[0x47c - 0x478];
	long field_47c;
	long field_480;
	// Initialized as four consecutive floats by 0x004dacb8.
	float field_484[4];
	char pad494[0x4b4 - 0x494];
	// HYPOTHESIS: set by the creators: 1.0f, 0.5f or 2.0f.
	float field_4b4;
	// HYPOTHESIS: set by the creators from the table at 0x0079e0d0, or to 1 by the fighter ones.
	long field_4b8;
	unsigned char field_4bc;
	char pad4bd[0x4c0 - 0x4bd];
};

typedef char tDroneRack_size_is_0x4c0[ sizeof( tDroneRack ) == 0x4c0 ? 1 : -1 ];

#endif	// tDroneRack_h
