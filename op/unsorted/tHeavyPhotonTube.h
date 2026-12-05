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
	// 0x004dffc4: (owner, a four-integer value), as tPlasmaLauncher's.
	tHeavyPhotonTube(int param_1, fn_004e1e99_arg* param_2);

	virtual float vfunction119();

	// Offsets 0x04 to 0x14b are tBaseWeapon's members.
	char pad14c[0x478 - 0x14c];
};

typedef char tHeavyPhotonTube_size_is_0x478[ sizeof( tHeavyPhotonTube ) == 0x478 ? 1 : -1 ];

#endif	// tHeavyPhotonTube_h
