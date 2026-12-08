//	tHeavyDisruptorTube.h: tHeavyDisruptorTube, a heavy disruptor tube, a weapon system, as its creator uses it.
// Evidence:  class (RTTI; original file unknown). Constructor 0x004df63f is called from its creators
//            with an allocation of 0x478 bytes.

#ifndef tHeavyDisruptorTube_h
#define tHeavyDisruptorTube_h 1

#include "unsorted/tBaseWeapon.h"

// HYPOTHESIS: only what the creators use is declared; the slots they call are tBaseWeapon's.
class tHeavyDisruptorTube : public tBaseWeapon
{
public:
	// 0x004df63f: (owner, a four-integer value), as tPlasmaLauncher's.
	tHeavyDisruptorTube(int param_1, fn_004e1e99_arg* param_2);

	// 0x004df7ca, vftable offset 0x1d8.
	virtual float vfunction119();

	// Offsets 0x04 to 0x14b are tBaseWeapon's members.
	char pad14c[0x478 - 0x14c];
};

typedef char tHeavyDisruptorTube_size_is_0x478[ sizeof( tHeavyDisruptorTube ) == 0x478 ? 1 : -1 ];

#endif	// tHeavyDisruptorTube_h
