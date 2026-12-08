//	tAntiDroneRack.h: tAntiDroneRack, an anti-drone rack, a weapon system, as its creator uses it.
// Evidence:  class (RTTI; original file unknown). Constructor 0x004d8c78 is called from its creators
//            with an allocation of 0x4a8 bytes.

#ifndef tAntiDroneRack_h
#define tAntiDroneRack_h 1

#include "unsorted/tBaseWeapon.h"

// HYPOTHESIS: only what the creators use is declared; the slots they call are tBaseWeapon's.
class tAntiDroneRack : public tBaseWeapon
{
public:
	// 0x004d8c78: (owner, a four-integer value), as tPlasmaLauncher's.
	tAntiDroneRack(int param_1, fn_004e1e99_arg* param_2);

	virtual void vfunction102();
	virtual float vfunction118(unsigned char param_1);

	// Offsets 0x04 to 0x14b are tBaseWeapon's members.
	char pad14c[0x478 - 0x14c];
	long field_478;
	char pad47c[0x490 - 0x47c];
	long field_490;
	char pad494[0x4a8 - 0x494];
};

typedef char tAntiDroneRack_size_is_0x4a8[ sizeof( tAntiDroneRack ) == 0x4a8 ? 1 : -1 ];

#endif	// tAntiDroneRack_h
