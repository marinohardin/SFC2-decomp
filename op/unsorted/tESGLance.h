//	tESGLance.h: tESGLance, a weapon system, as its creator and its members here use it.
// Evidence:  class (RTTI; original file unknown).

#ifndef tESGLance_h
#define tESGLance_h 1

#include "unsorted/tBaseWeapon.h"

// tESGLance derives from tBaseWeapon (RTTI; the constructor 0x004ddddd calls tBaseWeapon's
// 0x004d70eb). Its vftable 0x007a7058 has tBaseWeapon's 148 slots and no more, so it adds no
// virtual; the overrides below are the slots whose body is the lance's own, with tBaseWeapon's
// signatures (each body's `ret N` and result register agree). Slot 1 is the scalar deleting
// destructor the symbol table gives tTRBeam (0x004eb3c7): the lance has no destructor of its own.
// It has no members of its own either: the constructor writes only tBaseWeapon's, and its size
// is tBaseWeapon's.
class tESGLance : public tBaseWeapon
{
public:
	// 0x004ddddd: (owner, a four-integer value), as tPlasmaLauncher's.
	tESGLance(int param_1, fn_004e1e99_arg* param_2);
	virtual unsigned mStreamOutSystemSpecificData(tSFCStream &s, unsigned aFlags, unsigned mode);	// 0x004ddea1
	virtual void vfunction65(char param_1);	// 0x004ddf45
	virtual float vfunction114(unsigned char param_1, int param_2, int param_3);	// 0x004de02c
	virtual float vfunction118(unsigned char param_1);	// 0x004de023
	virtual void vfunction124(int param_1);	// 0x004ddf73
	virtual int vfunction133();	// 0x004ddf0b
	// HYPOTHESIS: 0x004df93d returns a whole eax (an int), unlike the bool slot it overrides.
	virtual bool vfunction134();	// 0x004df93d
	virtual int vfunction136(char param_1);	// 0x004de0fe
	virtual char vfunction140();	// 0x004eb3bf: returns field_110
	virtual float vfunction142(char param_1, unsigned char param_2);	// 0x004ddfec
	virtual float vfunction143(char param_1, unsigned char param_2);	// 0x004ddfb9
	virtual void vfunction148();	// 0x004ddee6

	// 0x004de01f returns 0x10; 0x004de035 calls it on the lance.
	int fn_004de01f();
	void fn_004de035(float param_1);
	// Offsets 0x04 to 0x14b are tBaseWeapon's members.
	char pad14c[0x470 - 0x14c];
};

typedef char tESGLance_size_is_0x470[ sizeof( tESGLance ) == 0x470 ? 1 : -1 ];

#endif	// tESGLance_h
