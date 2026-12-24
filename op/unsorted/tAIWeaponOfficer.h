//	tAIWeaponOfficer.h: tAIWeaponOfficer, the base of the AI officers that fire a ship's weapons.
// Evidence:  class (RTTI; original file unknown). vftables 0x007afc0c (tAIOfficer part) and
//            0x007afbfc (tPriorityPowerRequest part); 0x0051874f allocates its derived
//            tAIMaulerOfficer, which adds no member, with 0x400 bytes.

#ifndef tAIWeaponOfficer_h
#define tAIWeaponOfficer_h 1

#include "port/types.h"
#include "unsorted/tAIOfficer.h"
#include "unsorted/tPriorityPowerRequest.h"
#include "unsorted/fn_004288d1_Data.h"

class tObject_00429103;

// HYPOTHESIS: a weapon of the ship; only the value compared with the officer's range at
// 0xf8 and slot 134 (offset 0x214), a test returning a bool, are known.
class tObject_0042496f_weapon
{
public:
	virtual void vfunction1();
	virtual void vfunction2();
	virtual void vfunction3();
	virtual void vfunction4();
	virtual void vfunction5();
	virtual void vfunction6();
	virtual void vfunction7();
	virtual void vfunction8();
	virtual void vfunction9();
	virtual void vfunction10();
	virtual void vfunction11();
	virtual void vfunction12();
	virtual void vfunction13();
	virtual void vfunction14();
	virtual void vfunction15();
	virtual void vfunction16();
	virtual void vfunction17();
	virtual void vfunction18();
	virtual void vfunction19();
	virtual void vfunction20();
	virtual void vfunction21();
	virtual void vfunction22();
	virtual void vfunction23();
	virtual void vfunction24();
	virtual void vfunction25();
	virtual void vfunction26();
	virtual void vfunction27();
	virtual void vfunction28();
	virtual void vfunction29();
	virtual void vfunction30();
	virtual void vfunction31();
	virtual void vfunction32();
	virtual void vfunction33();
	virtual void vfunction34();
	virtual void vfunction35();
	virtual void vfunction36();
	virtual void vfunction37();
	virtual void vfunction38();
	virtual void vfunction39();
	virtual void vfunction40();
	virtual void vfunction41();
	virtual void vfunction42();
	virtual void vfunction43();
	virtual void vfunction44();
	virtual void vfunction45();
	virtual void vfunction46();
	virtual void vfunction47();
	virtual void vfunction48();
	virtual void vfunction49();
	virtual void vfunction50();
	virtual void vfunction51();
	virtual void vfunction52();
	virtual void vfunction53();
	virtual void vfunction54();
	virtual void vfunction55();
	virtual void vfunction56();
	virtual void vfunction57();
	virtual void vfunction58();
	virtual void vfunction59();
	virtual void vfunction60();
	virtual void vfunction61();
	virtual void vfunction62();
	virtual void vfunction63();
	virtual void vfunction64();
	// HYPOTHESIS: slot 65 (offset 0x100) takes a byte of one of the officer's objects at 0x128.
	virtual void vfunction65(int8u param_1);
	// HYPOTHESIS: slot 66 (offset 0x104) returns an unsigned byte; 0x005113c3 zero-extends it.
	virtual int8u vfunction66();
	virtual void vfunction67();
	virtual void vfunction68();
	virtual void vfunction69();
	virtual void vfunction70();
	virtual void vfunction71();
	virtual void vfunction72();
	virtual void vfunction73();
	virtual void vfunction74();
	virtual void vfunction75();
	virtual void vfunction76();
	virtual void vfunction77();
	virtual void vfunction78();
	virtual void vfunction79();
	virtual void vfunction80();
	virtual void vfunction81();
	virtual void vfunction82();
	virtual void vfunction83();
	virtual void vfunction84();
	virtual void vfunction85();
	virtual void vfunction86();
	virtual void vfunction87();
	virtual void vfunction88();
	virtual void vfunction89();
	virtual void vfunction90();
	virtual void vfunction91();
	virtual void vfunction92();
	virtual void vfunction93();
	virtual void vfunction94();
	virtual void vfunction95();
	virtual void vfunction96();
	virtual void vfunction97();
	virtual void vfunction98();
	virtual void vfunction99();
	virtual void vfunction100();
	virtual void vfunction101();
	virtual void vfunction102();
	virtual void vfunction103();
	virtual void vfunction104();
	virtual void vfunction105();
	// HYPOTHESIS: a signed byte 0x005143d2 scales each weapon's value by; meaning not known.
	virtual char vfunction106();
	virtual void vfunction107();
	virtual void vfunction108();
	virtual void vfunction109();
	virtual void vfunction110();
	virtual void vfunction111();
	virtual void vfunction112();
	virtual void vfunction113();
	virtual void vfunction114();
	virtual void vfunction115();
	virtual void vfunction116();
	virtual void vfunction117();
	virtual void vfunction118();
	virtual void vfunction119();
	// HYPOTHESIS: slot 120 (offset 0x1dc) returns a float for a byte; 0x00511531 discards it.
	virtual float vfunction120(int8u param_1);
	virtual void vfunction121();
	virtual void vfunction122();
	virtual void vfunction123();
	virtual void vfunction124();
	virtual void vfunction125();
	virtual void vfunction126();
	virtual void vfunction127();
	virtual void vfunction128();
	virtual void vfunction129();
	virtual void vfunction130();
	virtual void vfunction131();
	virtual void vfunction132();
	virtual void vfunction133();
	virtual bool vfunction134();
	// HYPOTHESIS: slot 135 (offset 0x218) returns a float for an integer argument.
	virtual float vfunction135(int param_1);
	// HYPOTHESIS: slot 136 (offset 0x21c) takes an integer and returns a test as an int.
	virtual int vfunction136(int param_1);
	// HYPOTHESIS: slot 137 (offset 0x220) is a test as an int, from 0x005135af.
	virtual int vfunction137();
	// HYPOTHESIS: slot 138 (offset 0x224) is another test returning a bool.
	virtual bool vfunction138();
	virtual void vfunction139();
	virtual void vfunction140();
	virtual void vfunction141();
	// HYPOTHESIS: slots 142 and 143 (offsets 0x234 and 0x238), from 0x00513a0b: each returns a
	// float for -1 and the index of one of the officer's objects at 0x128.
	virtual float vfunction142(int param_1, int param_2);
	virtual float vfunction143(int param_1, int param_2);
	virtual void vfunction144();
	virtual void vfunction145();
	virtual void vfunction146();
	virtual void vfunction147();
	virtual void vfunction148();
	virtual void vfunction149();
	virtual void vfunction150();
	virtual void vfunction151();
	virtual void vfunction152();
	// HYPOTHESIS: slot 153 (offset 0x260) takes a byte flag; 0x00511bd0 passes 1.
	virtual void vfunction153(int8u param_1);

	char field_0x4[0xf4];
	int field_0xf8;
};

// HYPOTHESIS: one of the officer's 15 weapon entries at 0x38: the weapon and its index in
// the ship's weapon list, with two fields not yet understood.
class tObject_00513eb6_entry
{
public:
	tObject_00513eb6_entry()
	{
		fWeapon = 0;
		fIndex = 0;
		field_0x8 = 0;
		field_0xc = 0;
	}

	tObject_0042496f_weapon *fWeapon;     // +0x0
	int8u fIndex;                         // +0x4
	int field_0x8;                        // +0x8
	int8u field_0xc;                      // +0xc
};

// HYPOTHESIS: the six 0x10-byte objects at 0x128; its constructors are 0x00513d44 and 0x00513d5c.
class tObject_00513d44
{
public:
	tObject_00513d44();
	// HYPOTHESIS: 0x00513d5c, the constructor that fills the object; 0x00513a0b assigns from it.
	tObject_00513d44(char param_1, float param_2, float param_3, int8u param_4, char param_5);

	char field_0x0;            // +0x0
	// HYPOTHESIS: from 0x005146f0 only: a byte passed to slot 65 of a weapon.
	int8u field_0x1;           // +0x1
	char field_0x2[0x2];       // +0x2
	// HYPOTHESIS: from 0x005147ab only: two floats and the index of the next object, -1 for
	// none, which chains the objects; their meaning is not known.
	float field_0x4;           // +0x4
	float field_0x8;           // +0x8
	int8u field_0xc;           // +0xc
	char field_0xd[0x3];       // +0xd
};

// HYPOTHESIS: the four 0x9c-byte objects at 0x188, constructed by 0x00513d0f.
class tObject_00513d0f
{
public:
	tObject_00513d0f();
	// HYPOTHESIS: called by 0x005142b3 before it refills the object; probably a reset.
	void fn_00513d1b();

	// HYPOTHESIS: from 0x00514141 only: a float, a flag per weapon entry from +0x4, and a
	// value per weapon entry from +0x60. From 0x005146f0: per weapon entry, an index into
	// the objects at 0x128 from +0x13 and a float from +0x24.
	float field_0x0;           // +0x0
	char field_0x4[15];        // +0x4
	char field_0x13[15];       // +0x13
	float field_0x24[15];      // +0x24
	int field_0x60[15];        // +0x60
};

// HYPOTHESIS: one 0x14-byte entry of the object below, as 0x005143d2 reads it: a byte at
// +0x4 that is 0xff for an unused entry, and two floats; their meaning is not known.
class tObject_005142b3_entry
{
public:
	int field_0x0;          // +0x0
	int8u field_0x4;        // +0x4
	char field_0x5[7];      // +0x5
	float field_0xc;        // +0xc
	float field_0x10;       // +0x10
};

// HYPOTHESIS: the object 0x005142b3 takes as its third argument: 32 entries and their count
// at 0x280, which must be positive; 0x005143d2 reads at most 15 of them.
class tObject_005142b3
{
public:
	tObject_005142b3_entry field_0x0[32];   // +0x0
	int field_0x280;                        // +0x280
};

// HYPOTHESIS: the object 0x005142b3 takes from the ship's 0x004156e3 and passes on to slot 15;
// only its test at 0x00429103 is known.
class tObject_00429103 : public fn_004288d1_Data
{
public:
	bool fn_00429103(float param_1, int param_2, int param_3);
	// HYPOTHESIS: from 0x00514599 only: a weapon entry's index and two fields of an entry of
	// tObject_005142b3; the meaning of the value is not known.
	float fn_004291a7(int param_1, int param_2, int8u param_3);
	// HYPOTHESIS: from 0x00512711 only (tAIHeavyPhaserOfficer's slot 18): the weapon index of
	// the officer's entry (+0x4 of an entry at 0x38) and the two fields of a
	// tObject_005142b3_entry; the body uses only the byte, and the result is not used there.
	int8u fn_00428ce4(int param_1, int param_2, int8u param_3);
	// HYPOTHESIS: from 0x00511aaa and 0x005138bf: the weapon index, the first field of a
	// tObject_005142b3_entry and the distance to the target.
	float fn_00429220(int param_1, int param_2, float param_3);
	// HYPOTHESIS: these three from 0x0051a0b1 only. 0x00428cc3 turns a kind and a distance into
	// a byte, 0xff for none, that 0x00429130 takes with a weapon index and the target's ID;
	// 0x004290ee returns how many values 0x00429103's third argument has for a weapon index.
	int8u fn_00428cc3(int param_1, float param_2);
	int8u fn_004290ee(int param_1);
	float fn_00429130(int param_1, int param_2, int param_3, int8u param_4, float param_5);
};

// HYPOTHESIS: one 0x80-byte row of the global at 0x0096da08, filled by slot 15 for one
// entry of the object above: the entry's value, two values per weapon entry, and a flag.
class tObject_0096da08_row
{
public:
	float field_0x0;           // +0x0
	float field_0x4[15];       // +0x4
	float field_0x40[15];      // +0x40
	bool field_0x7c;           // +0x7c
};

// HYPOTHESIS: the global at 0x0096da08, passed by address to slots 15 to 17 of the officer;
// slot 15 fills one row per entry, at most 15, and slot 17 picks the row.
class tObject_0096da08
{
public:
	tObject_0096da08_row fRows[15];
};

// HYPOTHESIS: the bases and the fields are recovered from the constructor at 0x00513eb6 only.
class tAIWeaponOfficer : public tAIOfficer, public tPriorityPowerRequest
{
public:
	tAIWeaponOfficer(int aPowerParam, int aOfficerParam, int aMinType, int aMaxType);
	// HYPOTHESIS: the second constructor, 0x00513d82 (body 0x00513d8c): one type, stored at
	// +0x24, with -1 at +0x28 and +0x30; tAIMaulerOfficer's constructor passes 0x20.
	tAIWeaponOfficer(int aPowerParam, int aOfficerParam, int aType);
	virtual ~tAIWeaponOfficer();

	int fMinType;                             // +0x24
	int fMaxType;                             // +0x28
	int field_0x2c;                           // +0x2c
	int field_0x30;                           // +0x30
	int8u fNumEntries;                        // +0x34
	tObject_00513eb6_entry fEntries[15];      // +0x38
	tObject_00513d44 field_0x128[6];          // +0x128
	tObject_00513d0f field_0x188[4];          // +0x188
	int field_0x3f8;                          // +0x3f8
	int8u field_0x3fc;                        // +0x3fc

	// HYPOTHESIS: the getter of the entry count; the name and return type are not known.
	int8u fn_00513fd4();
	// HYPOTHESIS: counts the entries whose weapon passes the test in its slot 134; the name
	// is the analysis's.
	short vfunction7_for_tAIOfficer();
	// HYPOTHESIS: counts the entries whose weapon passes the test in slot 134 or whose value
	// from slot 135 is at most the argument; the meaning of the value is not known.
	short fn_00514011(float param_1);
	// HYPOTHESIS: as fn_00514011, counting only weapons whose value at 0xf8 is below 0x25;
	// what that value and the bound mean is not known.
	short fn_00514067(float param_1);
	// HYPOTHESIS: counts the entries whose weapon has a value at 0xf8 below 0x25 and passes
	// the test in slot 138; the name is the analysis's.
	short vfunction9_for_tAIOfficer();
	// HYPOTHESIS: counts the entries whose weapon passes the test in slot 138; the name is
	// the analysis's.
	short vfunction8_for_tAIOfficer();
	// HYPOTHESIS: the name is the analysis's.
	int vfunction6_for_tAIOfficer(int *param_1, char param_2, int param_3);
	// HYPOTHESIS: tests whether any weapon entry is flagged in the object 0x00514141 selects
	// with the same argument; the name is the analysis's.
	bool vfunction10_for_tAIOfficer(int *param_1);
	// HYPOTHESIS: the setter of the byte at 0x3fc; the name and meaning are not known.
	void fn_005142a6(int8u param_1);
	// HYPOTHESIS: the name is the analysis's.
	float vfunction11_for_tAIOfficer(int *param_1, int param_2, tObject_005142b3 *param_3, int param_4);

	// HYPOTHESIS: slots 15 to 17 (offsets 0x38 to 0x40), the first after tAIOfficer's; their
	// arguments are read from 0x005142b3's calls only.
	virtual int8u vfunction15(int *param_1, tObject_00429103 *param_2, tObject_005142b3 *param_3, tObject_0096da08 *param_4);

	virtual bool vfunction16(int param_1, float param_2, int8u param_3, tObject_0096da08 *param_4, int param_5, int param_6);

	virtual int8u vfunction17(int param_1, int8u param_2, tObject_0096da08 *param_3);
	// HYPOTHESIS: slots 18 and 19 (offsets 0x44 and 0x48); their arguments are read from
	// 0x005143d2's calls only.
	virtual float vfunction18(int8u param_1, tObject_00429103 *param_2, tObject_005142b3_entry *param_3);

	virtual float vfunction19(float param_1);
	// HYPOTHESIS: the name is the analysis's.
	void vfunction2_for_tAIOfficer(int *param_1, int param_2);
	// HYPOTHESIS: the name is the analysis's slot number; 0x005142b3 calls it after slot 12.
	virtual void vfunction13(int *param_1, int param_2);
	// HYPOTHESIS: the override of the power request's slot 3; the name is the analysis's.
	virtual float vfunction3_for_tPriorityPowerRequest(int *param_1, int param_2, float param_3);

};

typedef char tAIWeaponOfficer_size_check[ sizeof( tAIWeaponOfficer ) == 0x400 ? 1 : -1 ];

#endif	// tAIWeaponOfficer_h
