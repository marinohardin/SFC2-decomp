//	tShadowBase.h: tShadowShip (RTTI, vtable 0x007a1048) and tShadowBase (RTTI, vtable
//	0x007a0fd0), the connector side of the shadow classes; tShadowPlayer (0x007a10c4) and
//	tShadowTarget (0x007a114c) derive from tShadowBase.
// Evidence:  class (RTTI: tShadowBase is a tShadowShip, a tConnector; original file unknown)

#ifndef tShadowBase_h
#define tShadowBase_h 1

#include "unsorted/tConnector.h"
#include "unsorted/tValueBase.h"
#include "unsorted/tShadowValues.h"

class tEntity;
class tString;
class tSensorGroupSystem;
class fn_004a9d1b_Object;
class fn_004a7639_Object;

// HYPOTHESIS: the value a tValueWeaponStat holds, 0x60 bytes. Its constructor (0x004cf379) is
// out of line; the fields are named by offset, from what it stores.
class tWeaponStat
{
public:
	tWeaponStat();

	long m00;
	long m04;
	char m08;
	bool m09;	// 0x004d5d9a passes it to a bool argument with no conversion
	long m0c;
	float m10[5];
	float m24;
	long m28;
	float m2c;
	long m30;
	long m34;
	long m38[10];
	// MATCH-ONLY: inline readers of m24 and of m10's elements; 0x004a7ee6 compares two values that
	// are each the result of a call, where plain members would compare against a memory operand.
	float get_m24() const { return m24; }
	float get_m10( int i ) const { return m10[i]; }
	// 0x004d6341 passes these two and m2c on as the results of calls too.
	float get_m2c() const { return m2c; }
};

// HYPOTHESIS: the value a tValueIntStat holds, 0x10 bytes; its constructor is inline
// (0x004a7151 stores these four values after tValueBase's constructor).
class tInternalStat
{
public:
	tInternalStat() : m00( -1 ), m04( 0xd ), m08( 0 ), m0c( 1.0f ) {}

	long m00;
	long m04;
	long m08;
	float m0c;
};

// RTTI names tValue<tWeaponStat>. Its slot 1 is the set step of tValue<T> (tValueBase.h), but
// this instantiation takes its T by value: 0x004a72a0 copies a whole tWeaponStat onto the stack
// for it. tValueBase.h types that slot as taking a long for every T (an exact caller,
// 0x0043e642, passes an int to it on a tMinMaxFloat), so this one is spelled out.
template <>
class tValue<tWeaponStat> : public tValueBase
{
public:
	virtual void vfunction2( tWeaponStat param_1 );
	// HYPOTHESIS: the inline read of tValue<T>; 0x004d5d9a copies the whole value for one field.
	operator tWeaponStat() const { return m18; }

	tWeaponStat m18;
};

// RTTI: tValueWeaponStat : tValue<tWeaponStat> (vtable 0x007a55b0, 0x78 bytes); slot 1 is its
// own (0x004cf610). The constructor is implicit; 0x004cf3c4 is its out-of-line copy, made for the
// array in tShadowBase.
class tValueWeaponStat : public tValue<tWeaponStat>
{
public:
	virtual void vfunction2( tWeaponStat param_1 );
	// HYPOTHESIS: takes the value 0x004a7639 reads from a slot of the weapon (0 to clear it).
	void fn_004cf55c( long param_1 );
	// HYPOTHESIS: takes the index of the ship's array of weapons and a flag (1 when the
	// weapon was put in it, 0 when it was taken out).
	void fn_004cf574( long param_1, long param_2 );
	// HYPOTHESIS: two setters of the stat, the second shared with tValueIntStat's and
	// tValueCaptureStat's (0x004cf5ac stores the second value).
	void fn_004cf42a( long param_1 );
	// HYPOTHESIS: another setter 0x004a9b0d calls, with a count (a slot's result plus one). The one
	// for the weapon's kind is 0x004cf594, declared on tValueIntStat.
	void fn_004cf4e0( long param_1 );
	// HYPOTHESIS: setters 0x004a7ee6 calls to copy the weapon's values into the stat: one takes
	// an index (0 to 4) and a float, the others one value each.
	void fn_004cf442( long param_1, float param_2 );
	void fn_004cf544( long param_1 );
	void fn_004cf494( float param_1 );
	void fn_004cf3fa( char param_1 );
	void fn_004cf4f8( float param_1 );
	void fn_004cf412( char param_1 );
};

// RTTI names tValue<tInternalStat>. As tValue<tWeaponStat>, its slot 1 takes the value by value:
// 0x004a46f8 (ret 0x10) copies four words from the stack.
template <>
class tValue<tInternalStat> : public tValueBase
{
public:
	// MATCH-ONLY: written out so that 0x004a7151 expands it; VC6 calls the implicit one there.
	__forceinline tValue() {}
	virtual void vfunction2( tInternalStat param_1 );
	// The inline read of tValue<T>, as tValue<tWeaponStat>'s.
	operator tInternalStat() const { return m18; }

	tInternalStat m18;
};

// RTTI: tValueIntStat : tValue<tInternalStat> (vtable 0x007a109c, 0x28 bytes); slot 1 is its
// own (0x004a46f8). The constructor is implicit; 0x004a7151 is its out-of-line copy, made for
// the array in tShadowBase.
class tValueIntStat : public tValue<tInternalStat>
{
public:
	virtual void vfunction2( tInternalStat param_1 );
	// HYPOTHESIS: three setters, each taking one integer; 0x004a72a0 resets with (-1), (0), (-1).
	void fn_004cf315( long param_1 );
	// Stores the value's first word (+0x18). The linker kept one copy for every value object that
	// starts with a long: the weapon and capture stats and the drop lists call it through a cast.
	void fn_004cf594( long param_1 );
	void fn_004cf5ac( long param_1 );
	// HYPOTHESIS: stores a float (the ratio 0x004a808c computes).
	void fn_004cf32d( float param_1 );
};

// tShadowShip adds slots 3 to 19 to tConnector's three; ten are pure (_purecall, 0x00737f86) and
// the rest are the shared empty bodies (0x004bd431 `ret`, 0x00401038 `ret 4`, 0x005d6ef4
// `ret 8`). vfunctionN is slot N-1. HYPOTHESIS: the argument and return types are placeholders
// from the overrides in tShadowBase, tShadowPlayer and tShadowTarget (their `ret N`); an override
// must repeat the signature exactly.
class tShadowShip : public tConnector
{
public:
	tShadowShip() {}
	// HYPOTHESIS: the ship's object at +0x28, first after tConnector's: tShadowTarget's members
	// store it and read its fields (0x004a96c5).
	void *m28;
	virtual long vfunction4() = 0;
	virtual long vfunction5() = 0;
	virtual void vfunction6( long param_1 ) = 0;
	virtual long vfunction7() = 0;
	virtual void vfunction8() = 0;
	virtual void vfunction9( long param_1 ) = 0;
	virtual void vfunction10( long param_1 ) = 0;
	virtual void vfunction11( long param_1 ) = 0;
	virtual void vfunction12() = 0;
	virtual void vfunction13() = 0;
	virtual void vfunction14() {}
	virtual void vfunction15( long param_1 ) {}
	virtual void vfunction16( long param_1 ) {}
	virtual void vfunction17( long param_1, long param_2 ) {}
	virtual void vfunction18( long param_1, long param_2 ) {}
	virtual void vfunction19() {}
	virtual void vfunction20( char param_1 ) {}
};

// HYPOTHESIS: the object tShadowBase's m30 points at (set by slot 9 and slot 8, which look values
// up in it by name); 0x004a84df calls its slot 41. Only the slots a function here calls are
// declared.
class fn_004a84df_Object
{
public:
	// HYPOTHESIS: finds an object in the group by name (0x004bec6b); the group is also at
	// tShadowBase's m38.
	fn_004a9d1b_Object *fn_004bec6b( const char *aName );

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
};

// HYPOTHESIS: what the 25 entries of tShadowBase's mc18 point at (a weapon or system of the
// ship); its class is not known. Only slot 12 (a kind, 0x004a7639 tests it against 0x1f to 0x29),
// slot 62 (called by 0x004a7c5b) and slot 128 (an int) are used.
class fn_004a7639_Object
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
	virtual int vfunction13();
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
	virtual bool vfunction28();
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
	virtual int vfunction56();
	virtual void vfunction57();
	virtual int vfunction58();
	virtual void vfunction59();
	virtual void vfunction60();
	virtual void vfunction61();
	virtual void vfunction62();
	virtual void vfunction63();
	virtual bool vfunction64();
	virtual void vfunction65();
	virtual char vfunction66();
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
	virtual float vfunction79();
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
	virtual int vfunction104();
	virtual void vfunction105();
	virtual char vfunction106();
	virtual void vfunction107();
	virtual void vfunction108();
	virtual float vfunction109();
	virtual float vfunction110();
	virtual float vfunction111();
	virtual unsigned char vfunction112( float param_1 );
	virtual float vfunction113( float param_1, long param_2, long param_3 );
	virtual void vfunction114();
	virtual void vfunction115();
	virtual float vfunction116( unsigned char param_1 );
	virtual void vfunction117();
	virtual float vfunction118( unsigned char param_1 );
	virtual void vfunction119();
	virtual void vfunction120();
	virtual void vfunction121();
	virtual void vfunction122();
	virtual void vfunction123();
	virtual void vfunction124();
	virtual void vfunction125();
	virtual void vfunction126();
	virtual void vfunction127();
	virtual void vfunction128();
	virtual int vfunction129();
	virtual void vfunction130();
	virtual void vfunction131();
	virtual char vfunction132( long param_1 );
	virtual int vfunction133();
	virtual unsigned char vfunction134();
	virtual float vfunction135( long param_1 );
	// HYPOTHESIS: an inlined test of mf8, with no address of its own; the name is descriptive.
	bool isKind8ToE() const { return mf8 >= 8 && mf8 <= 0xe; }
	char m04[0x34];
	// HYPOTHESIS: a float 0x004a7ee6 hands the stat when the weapon is not of the kinds 8 to 0xe.
	float m38;
	char m3c[0xbc];
	// HYPOTHESIS: a kind; 0x004a884c tests it against 8 to 0xe.
	long mf8;
	char mfc[0x3a];
	// HYPOTHESIS: a flag 0x004a88ea sets on every weapon it finds in a ship's array.
	char m136;
};

// HYPOTHESIS: what tShadowBase's mfc4, mfc8 and mfcc point at, and the two objects the one at mfc0
// holds; its class is not known. A ratio is taken of what slots 55 and 57 return, and slots 95
// and 96 are tests. Only the slots a function here calls are used.
class fn_004a808c_Object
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
	virtual int vfunction56();
	virtual void vfunction57();
	virtual int vfunction58();
	virtual void vfunction59();
	virtual void vfunction60();
	virtual void vfunction61();
	virtual void vfunction62();
	virtual void vfunction63();
	virtual void vfunction64();
	virtual void vfunction65();
	virtual void vfunction66();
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
	virtual bool vfunction96();
	virtual bool vfunction97();
};

// HYPOTHESIS: the object mfc0 points at: two of the above at +0x80 and +0x84 (0x004a812b).
class fn_004a812b_Group
{
public:
	char m00[0x80];
	fn_004a808c_Object *m80;
	fn_004a808c_Object *m84;
};

// HYPOTHESIS: what the six entries of tShadowBase's me74 point at; its class is not known. Slot 108,
// a test, is used by 0x004a9386; 0x004a7d59 also takes a ratio of slots 55 and 57 (as 0x004a808c
// does), a float from slot 99 and an integer from slot 105.
class fn_004a9386_Object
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
	virtual int vfunction56();
	virtual void vfunction57();
	virtual int vfunction58();
	virtual void vfunction59();
	virtual void vfunction60();
	virtual void vfunction61();
	virtual void vfunction62();
	virtual void vfunction63();
	virtual void vfunction64();
	virtual void vfunction65();
	virtual void vfunction66();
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
	virtual float vfunction100();
	virtual void vfunction101();
	virtual void vfunction102();
	virtual void vfunction103();
	virtual void vfunction104();
	virtual void vfunction105();
	virtual int vfunction106();
	virtual void vfunction107();
	virtual void vfunction108();
	virtual bool vfunction109();
};

// HYPOTHESIS: what slot 80 of a ship's system object returns (0x004a851c puts the text of a
// message on it); its class is not known.
class fn_004a851c_Object
{
public:
	void fn_0043ae3e( long param_1, tString &param_2 );
};

// HYPOTHESIS: what the slot 83 of a ship's system object returns (0x004a9803 reads two values
// from it, a count of 16 bits and a float); its class is not known.
class fn_004a9803_Object
{
public:
	unsigned short fn_004380e2( long param_1 );
	// HYPOTHESIS: the parameter types; 0x004509ac passes a new count and the 1 it gives fn_004380e2.
	void fn_00437a2f( unsigned short param_1, long param_2 );
	float fn_00438105();
};

// HYPOTHESIS: the object at +0xad4 of a ship, as 0x004a99eb sees it: slots 101 to 106 (offsets
// 0x190 to 0x1a4) each return one of the six objects tShadowBase keeps in me74, and slot 148 (offset 0x24c)
// returns the weapon for a slot number (0x31 plus the index). vfunction18 takes one argument
// (0x004a6360 passes 1).
class fn_004a99eb_Object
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
	virtual void vfunction18( long param_1 );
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
	virtual void vfunction65();
	virtual void vfunction66();
	virtual void vfunction67();
	virtual void vfunction68();
	virtual void vfunction69();
	virtual void vfunction70();
	virtual void vfunction71();
	virtual void vfunction72();
	virtual void vfunction73();
	virtual void vfunction74();
	virtual void vfunction75();
	virtual fn_004a808c_Object *vfunction76();
	virtual void vfunction77();
	virtual void vfunction78();
	virtual void vfunction79();
	virtual void vfunction80();
	virtual fn_004a851c_Object *vfunction81();
	virtual void vfunction82();
	virtual void vfunction83();
	virtual fn_004a9803_Object *vfunction84();
	virtual tSensorGroupSystem *vfunction85();
	virtual void vfunction86();
	virtual void vfunction87();
	virtual fn_004a808c_Object *vfunction88();
	virtual fn_004a808c_Object *vfunction89();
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
	virtual fn_004a9386_Object *vfunction101();
	virtual fn_004a9386_Object *vfunction102();
	virtual fn_004a9386_Object *vfunction103();
	virtual fn_004a9386_Object *vfunction104();
	virtual fn_004a9386_Object *vfunction105();
	virtual fn_004a9386_Object *vfunction106();
	virtual void vfunction107();
	virtual void vfunction108();
	virtual void vfunction109();
	virtual void vfunction110();
	virtual long vfunction111( long param_1 );
	virtual void vfunction112();
	virtual void vfunction113();
	virtual void vfunction114();
	virtual void vfunction115();
	virtual void vfunction116();
	virtual void vfunction117();
	virtual void vfunction118();
	virtual void vfunction119();
	virtual void vfunction120();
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
	virtual void vfunction134();
	virtual void vfunction135();
	virtual void vfunction136();
	virtual void vfunction137();
	virtual void vfunction138();
	virtual void vfunction139();
	virtual void vfunction140();
	virtual void vfunction141();
	virtual void vfunction142();
	virtual void vfunction143();
	virtual void vfunction144();
	virtual void vfunction145();
	virtual void vfunction146();
	virtual void vfunction147();
	virtual fn_004a7639_Object *vfunction148( long param_1 );
};

// HYPOTHESIS: what 0x004a9d1b finds by name in the group at tShadowBase's m38; its class is not
// known. Only slots 14, 47 (a name), 48 and 50 are used.
class fn_004a9d1b_Object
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
	virtual void vfunction15( long param_1 );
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
	virtual void vfunction48( const char *param_1 );
	virtual void vfunction49( char param_1 );
	virtual void vfunction50();
	virtual void vfunction51( void *param_1 );
	virtual void vfunction52();
	virtual void vfunction53();
};

// tShadowBase, 0xfd4 bytes (tShadowPlayer's members start at +0xfd4). It overrides slots 0, 2,
// 3, 5, 6, 7, 11 and 19, leaves 4, 8, 9, 10 and 12 pure, and adds slots 20 to 28. Every member
// is named by its offset; the names the object gives some of them (0x004a743a registers the
// values under "PhaserPower", "Weapon1"..., "Shield1"..., "Reinf1"..., "ShieldPowerR"...,
// "Engine1"..., "Cloak", "Sensors"...) are strings, not identifiers.
class tShadowBase : public tShadowShip
{
public:
	tShadowBase();
	virtual void fn_00401038( long param_1 );
	virtual long vfunction4();
	virtual void vfunction6( long param_1 );
	virtual long vfunction7() { return (long)m28; }
	virtual void vfunction8();
	virtual void vfunction12();
	virtual void vfunction20( char param_1 );
	virtual void vfunction21();
	virtual void vfunction22();
	virtual void vfunction23();
	virtual void vfunction24();
	virtual void vfunction25();
	virtual void vfunction26();
	virtual void vfunction27();
	virtual void vfunction28( long param_1, char param_2 );
	virtual void vfunction29( long *param_1, long param_2 );

	// HYPOTHESIS: the reset step, called by the constructor and by other members.
	void fn_004a72a0();
	// HYPOTHESIS: takes the entity of the player's ship (0x004a9386 looks it up by ID).
	void fn_004a836b( tEntity *aEntity );

	long m2c;
	fn_004a84df_Object *m30;
	long m34;
	fn_004a84df_Object *m38;
	long m3c;
	fn_004a9d1b_Object *m40;
	fn_004a9d1b_Object *m44[6];
	long m5c;
	tValueWeaponStat m60[25];
	fn_004a7639_Object *mc18[25];
	tValue<long> mc7c[6];
	tValue<long> md24[6];
	tValue<long> mdcc[6];
	fn_004a9386_Object *me74[6];
	tValue<long> me8c[3];
	tValue<long> mee0;
	tValueIntStat mefc[4];
	tMinMaxFloat mf9c;
	fn_004a812b_Group *mfc0;
	fn_004a808c_Object *mfc4;
	fn_004a808c_Object *mfc8;
	fn_004a808c_Object *mfcc;
	char mfd0;
	char mfd1;
	char mfd2;
};

// tShadowPlayer (RTTI, vtable 0x007a10c4, 0xfe8 bytes): overrides slots 4, 8 to 17, 23 and 27 of
// tShadowBase's and leaves the rest. Its destructor stores its vtable and goes on into
// tShadowBase's implicit one. The members after tShadowBase's are named by offset.
class tShadowPlayer : public tShadowBase
{
public:
	tShadowPlayer();
	virtual ~tShadowPlayer();
	virtual long vfunction5();
	virtual void vfunction9( long param_1 );
	virtual void vfunction10( long param_1 );
	virtual void vfunction11( long param_1 );
	virtual void vfunction12();
	virtual void vfunction13();
	virtual void vfunction14();
	virtual void vfunction15( long param_1 );
	virtual void vfunction16( long param_1 );
	virtual void vfunction17( long param_1, long param_2 );
	virtual void vfunction18( long param_1, long param_2 );
	virtual void vfunction24();
	virtual void vfunction28( long param_1, char param_2 );
	// HYPOTHESIS: the step vfunction14 repeats while the player has an entity and mfd0 is set.
	void fn_004a851c();
	// HYPOTHESIS: a member 0x004a92a1 calls whenever the player has an entity.
	void fn_004a8b06();

	long mfd4;
	long mfd8;
	long mfdc;
	long mfe0;
	char mfe4;
};

typedef char tShadowBase_size_is_0xfd4[ sizeof( tShadowBase ) == 0xfd4 ? 1 : -1 ];

// HYPOTHESIS: the value a tValueCaptureStat holds, 0xc bytes; tValueCaptureStat's constructor
// sets it.
class tCaptureStat
{
public:
	long m00;
	long m04;
	float m08;
};

// RTTI names tValue<tCaptureStat>.
template <>
class tValue<tCaptureStat> : public tValueBase
{
public:
	tCaptureStat m18;
};

// RTTI: tValueCaptureStat : tValue<tCaptureStat> (vtable 0x007a11c8, 0x24 bytes). 0x004a95bb is
// its constructor's out-of-line copy, made for tShadowTarget.
class tValueCaptureStat : public tValue<tCaptureStat>
{
public:
	tValueCaptureStat();	// 0x004a95bb, in unsorted/tShadowTarget.cpp
	virtual void vfunction2( tCaptureStat param_1 );
	// HYPOTHESIS: setters on the stat's second and third value, each storing when the value
	// differs and then notifying with (3, 0); tValueIntStat shares the second's. The first's is
	// 0x004cf594, declared on tValueIntStat.
	void fn_004cf5ac( long param_1 );
	void fn_004cf5c4( float param_1 );
};

// tShadowTarget (RTTI, vtable 0x007a114c, 0x1100 bytes, the size 0x004a700d allocates). The
// destructor is implicit: 0x004a95f7 stores no vtable before it destroys the members and calls
// tShadowBase's (0x004a71c3); 0x004a95db is its scalar deleting destructor. Overrides
// slots 0, 4, 5, 7 to 13, 19 to 28 of tShadowBase's and adds slot 29 (vfunction30). Slots 20,
// 22, 24, 25 and 26 do their base's work only while mfd4 is 6 or less. The members after
// tShadowBase's are named by offset.
class tShadowTarget : public tShadowBase
{
public:
	tShadowTarget();
	virtual long vfunction5();
	virtual void vfunction6( long param_1 );
	virtual void vfunction8();
	virtual void vfunction9( long param_1 );
	virtual void vfunction10( long param_1 );
	virtual void vfunction11( long param_1 );
	virtual void vfunction12();
	virtual void vfunction13() {}
	virtual void vfunction21();
	virtual void vfunction22() {}
	virtual void vfunction23();
	virtual void vfunction24();
	virtual void vfunction25();
	virtual void vfunction26();
	virtual void vfunction27();
	virtual void vfunction28( long param_1, char param_2 );
	virtual void vfunction30();

	long mfd4;
	long mfd8;
	long mfdc;
	long mfe0;
	char mfe4;
	char mfe5;
	char mfe6;
	char mfe7;
	tValue<long> mfe8;
	tValueCaptureStat m1004;
	tValue<long> m1028;
	tValue<long> m1044;
	tShadowIntStr m1060;
	tShadowIntStr m10b0;
};

typedef char tShadowPlayer_size_is_0xfe8[ sizeof( tShadowPlayer ) == 0xfe8 ? 1 : -1 ];
typedef char tShadowTarget_size_is_0x1100[ sizeof( tShadowTarget ) == 0x1100 ? 1 : -1 ];

#endif	// tShadowBase_h
