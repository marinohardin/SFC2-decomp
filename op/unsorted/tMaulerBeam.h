//	tMaulerBeam.h: tMaulerBeam, the mauler beam, a weapon system, as its creator uses it.
// Evidence:  class (RTTI; original file unknown). Constructor 0x004e1591 is called from its creators
//            with an allocation of 0x478 bytes.

#ifndef tMaulerBeam_h
#define tMaulerBeam_h 1

#include "unsorted/tBaseWeapon.h"

// HYPOTHESIS: only what the creators use is declared; the slots they call are tBaseWeapon's.
class tMaulerBeam : public tBaseWeapon
{
public:
	// 0x004e1591: (owner, a four-integer value), as tPlasmaLauncher's.
	tMaulerBeam(int param_1, fn_004e1e99_arg* param_2);

	// Offsets 0x04 to 0x14b are tBaseWeapon's members.
	char pad14c[0x478 - 0x14c];
};

typedef char tMaulerBeam_size_is_0x478[ sizeof( tMaulerBeam ) == 0x478 ? 1 : -1 ];

#endif	// tMaulerBeam_h
