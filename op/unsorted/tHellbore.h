//	tHellbore.h: tHellbore, the hellbore, a weapon system, as its creator uses it.
// Evidence:  class (RTTI; original file unknown). Constructor 0x004e0a4f is called from its creators
//            with an allocation of 0x470 bytes.

#ifndef tHellbore_h
#define tHellbore_h 1

#include "unsorted/tBaseWeapon.h"

// HYPOTHESIS: only what the creators use is declared; the slots they call are tBaseWeapon's.
class tHellbore : public tBaseWeapon
{
public:
	// 0x004e0a4f: (owner, a four-integer value), as tPlasmaLauncher's.
	tHellbore(int param_1, fn_004e1e99_arg* param_2);

	// 0x004e0a0a, vftable offset 0x58.
	virtual unsigned mStreamOutSystemSpecificData(tSFCStream &s, unsigned aFlags, unsigned mode);

	// Offsets 0x04 to 0x14b are tBaseWeapon's members.
	char pad14c[0x470 - 0x14c];
};

typedef char tHellbore_size_is_0x470[ sizeof( tHellbore ) == 0x470 ? 1 : -1 ];

#endif	// tHellbore_h
