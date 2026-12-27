//	tEntity_Weapon.h: tEntity_Weapon, the weapon entity, and the base of tEntity_Seeker
//	(RTTI, vtable 0x00797430).
// Evidence:  class (RTTI: tEntity_Weapon is a tPhysicalEntity; original file unknown)

#ifndef tEntity_Weapon_h
#define tEntity_Weapon_h 1

#include "Source/entity/entity_physical.h"

// HYPOTHESIS: the size is 0x248: the constructor (0x0041c1ef) writes up to the byte at +0x245,
// and tEntity_Seeker's constructor, which runs it first, writes its own members from +0x260.
// The vtable (0x00797430) has 69 slots, the first 66 of them tPhysicalEntity's; this class
// overrides its pure slots 62, 64 and 65 and adds slots 66 to 68. vfunctionN is slot N-1, as in
// tPhysicalEntity.
class tEntity_Weapon : public tPhysicalEntity
{
public:
	tEntity_Weapon();

	virtual void vfunction5();
	virtual void vfunction11(tSFCStream &s, int32u mode);

	// Slots 62 and 64 are both filled by 0x00504078, which loads a float constant.
	virtual float vfunction63();
	virtual float vfunction65();
	// HYPOTHESIS: takes one stack argument and returns a short; this class returns 0.
	virtual short vfunction66( char aValue );
	// HYPOTHESIS: 0x0041c271 takes eight stack arguments (it reads up to +0x24 of its frame) and
	// stores two of them at +0x1c and +0x28; 0x0041dccf calls it directly with these types and
	// returns its char result.
	virtual char vfunction67( int, int, int, int, char, int *, char, float );
	// HYPOTHESIS: returns the ID at +0x1c4.
	virtual tID vfunction68();
	// HYPOTHESIS: returns the 4-byte member at +0x1f0.
	virtual int vfunction69();

	// HYPOTHESIS: 0x0041c26c, the destructor's thunk.
	void fn_0041c26c();
	void* scalar_deleting_destructor(unsigned char flags);

	// The constructor sets bit 0 of the properties at +0x20 and bit 2 of the flags at +0x18.
	char field_0x1bc[0x4];
	// The mode: 0x0041ddbd tests it against 1, 2, 4 and 0.
	char field_0x1c0;
	char field_0x1c1[0x3];
	// HYPOTHESIS: an ID; the constructor sets it to -1, and slot 67 (vfunction68 above) returns it.
	tID field_0x1c4;
	char field_0x1c8[0x4];
	// Archived as "fOffset".
	tPoint3 field_0x1cc;
	int field_0x1d8;
	char field_0x1dc[0x4];
	// HYPOTHESIS: a time; 0x0041d280 subtracts it from the clock and divides by +0x1e8.
	double field_0x1e0;
	// HYPOTHESIS: a double; the constructor loads it from the constant at 0x00797548.
	double field_0x1e8;
	int field_0x1f0;
	int field_0x1f4;
	char field_0x1f8[0x28];
	// HYPOTHESIS: a colour; 0x0041c271 sets it by the weapon's type.
	tPoint3 field_0x220;
	char field_0x22c[0x18];
	char field_0x244;
	char field_0x245;
	char field_0x246[0x2];
};

typedef char tEntity_Weapon_size_is_0x248[ sizeof( tEntity_Weapon ) == 0x248 ? 1 : -1 ];

#endif	// tEntity_Weapon_h
