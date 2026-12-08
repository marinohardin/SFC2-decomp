//	tDisruptorTube.h: tDisruptorTube, a disruptor tube, a weapon system, as its creator uses it.
// Evidence:  class (RTTI; original file unknown). Constructor 0x004d9b1e is called from its creators
//            with an allocation of 0x478 bytes.

#ifndef tDisruptorTube_h
#define tDisruptorTube_h 1

#include "unsorted/tBaseWeapon.h"

// HYPOTHESIS: partial class layout recovered from the creators and vftable.
class tDisruptorTube : public tBaseWeapon
{
public:
	// 0x004d9b1e: (owner, a four-integer value), as tPlasmaLauncher's.
	tDisruptorTube(int param_1, fn_004e1e99_arg* param_2);

	// 0x004da0ba, vftable offset 0x1d8.
	virtual float vfunction119();
	// 0x004d9bf4, vftable offset 0x244.
	virtual int vfunction146();

	// Offsets 0x04 to 0x14b are tBaseWeapon's members.
	char pad14c[0x478 - 0x14c];
};

typedef char tDisruptorTube_size_is_0x478[ sizeof( tDisruptorTube ) == 0x478 ? 1 : -1 ];

#endif	// tDisruptorTube_h
