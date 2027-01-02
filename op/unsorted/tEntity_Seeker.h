//	tEntity_Seeker.h: tEntity_Seeker, the seeking weapon entity (RTTI, vtable 0x007978fc), and
//	the base of tEntity_DriftingSeeker and tEntity_HellboreSeeker.
// Evidence:  class (RTTI: tEntity_Seeker is a tEntity_Weapon; original file unknown)

#ifndef tEntity_Seeker_h
#define tEntity_Seeker_h 1

#include "unsorted/tEntity_Weapon.h"

// HYPOTHESIS: the size is 0x288: the constructor (0x0041e042) calls tEntity_Weapon's, then
// writes its own members from +0x260 to the double at +0x280. The vtable has 71 slots; this
// class adds two (slots 69 and 70) and overrides, among others, slots 0, 2, 4, 5, 10, 13, 17,
// 20 to 23, 25, 30, 62, 65 and 66 (0x0041e0ad, 0x0041f5f5, 0x0041e74f, 0x0041eaf9, 0x0041e64f,
// 0x004203d5, 0x0041e0a9, 0x0042167b, 0x00420447, 0x0041e93f, 0x0041e94d, 0x0041e79a,
// 0x0041e627, 0x0041e09b, 0x0041e95a, 0x0041e0c9); their declarations are written with the
// functions; slot 62 is declared, as its type is now known.
class tEntity_Seeker : public tEntity_Weapon
{
public:
	tEntity_Seeker();
	virtual ~tEntity_Seeker();

	virtual void vfunction3();
	virtual void vfunction5();
	virtual void vfunction6(float aValue);

	virtual void vfunction11(tSFCStream &s, int32u mode);
	virtual float vfunction14();
	// HYPOTHESIS: the entity kind; the seeker answers 0xc.
	virtual int vfunction18();
	virtual void vfunction22(unsigned aIndex, void *aRecord);
	// HYPOTHESIS: slot 22, returns the int at +0x268 (0x0041e93f).
	virtual int vfunction23();
	// HYPOTHESIS: slot 23, the int at +0x268 over the int at +0x270 as a fraction.
	virtual float vfunction24();
	virtual void vfunction26(short a1, int a2, int a3, int a4, int a5);
	virtual bool vfunction31();

	// HYPOTHESIS: slot 62, returns the float at +0x260 (0x0041e09b).
	virtual float vfunction63();
	// Overrides tEntity_Weapon's slot 65 (0x0041e95a): the angle to the target, or of fDirection.
	virtual short vfunction66(char aValue);
	// Overrides tEntity_Weapon's slot 66 (0x0041e0c9); 0x0042064d passes its own arguments on.
	virtual char vfunction67(int, int, int, int, char, int *, char, float);
	// HYPOTHESIS: returns the "fActive" byte at +0x275 (0x0041e0a2); a plain byte load, so
	// the return type is char, not bool.
	virtual char vfunction70();
	// HYPOTHESIS: returns the int at +0x270.
	virtual int vfunction71();

	void* scalar_deleting_destructor(unsigned char flags);

	// HYPOTHESIS: places a point just ahead of an entity; slot 5 here and in
	// tEntity_DriftingSeeker passes its float as the third argument, which is not read.
	void fn_0041ea2c(tPoint3 *aPoint, tEntity *aEntity, float aUnused, int aFlag);
	// HYPOTHESIS: the member 0x0041eeaf and 0x0041ef62 call; it fills a kind byte, a
	// byte and a point of the create message they send.
	void fn_0041ee42( unsigned char *a, char *b, char *c );
	void fn_0041eeaf();
	void fn_0041ef62();
	// HYPOTHESIS: a member of this class, whose functions it follows; 0x0051a6cc adds its integer
	// result up for the seekers whose int at +0x1bc is 0 to 7.
	int fn_0041f042();
	// HYPOTHESIS: a member of this class; the destructor calls it when the int at +0x1bc is 0x33.
	void fn_0041f016();
	// HYPOTHESIS: a member of this class (it follows slot 21 in the unit); tests the int at
	// +0x1bc for 15 to 17 and the byte at +0x1c0 for 3.
	bool fn_00420493();

	tPoint3 fDirection;	// +0x248, named and archived by slot 10 (0x0041e64f)
	tPoint3 fVelocity;	// +0x254, named and archived by slot 10 (0x0041e64f)
	// HYPOTHESIS: a float; the constructor sets it to 0.0 and slot 62 returns it.
	float field_0x260;
	float field_0x264;
	// HYPOTHESIS: two ints, both 0x100 after construction; slot 23 divides the first by the
	// second as floats (fild, fidiv) and slot 22 returns the first.
	int field_0x268;
	int field_0x26c;
	int field_0x270;
	char field_0x274;
	char field_0x275;
	char field_0x276[0x2];
	int field_0x278;
	int field_0x27c;
	double field_0x280;
};

typedef char tEntity_Seeker_size_is_0x288[ sizeof( tEntity_Seeker ) == 0x288 ? 1 : -1 ];

class tFx_Base;

// HYPOTHESIS: the class of the 0xa0-byte entity tEntity_HellboreSeeker's slot 4 (0x004204b2)
// creates; RTTI names it, the base is taken to be tEntity. The constructor (0x0042135f) takes
// the seeker's target ID and the int at +0x26c.
class tEntity_HellboreBlast : public tEntity
{
public:
	tEntity_HellboreBlast( tID aTarget, int aValue );
	virtual ~tEntity_HellboreBlast();
	virtual void vfunction3();
	virtual void vfunction5();
	virtual int vfunction18();
	virtual void vfunction11(tSFCStream &s, int32u mode);
	virtual void vfunction22(unsigned aIndex, void *aRecord);

	// fn_0041089e, which places the entity at a point, is tEntity's: it writes only tEntity's
	// fCurrPos and fLastPos, and the tractor beam and the way point marker call the same
	// address.

	double fBirthTime;	// +0x88, named and archived by 0x00421549
	// HYPOTHESIS: the blast effect, a tFx_HellboreBlast by name; only tFx_Base's slot
	// (offset 0x24) is called on it by the destructor (0x004214de), and offset 0x28 by 0x0042152b.
	tFx_Base *field_0x90;
	float fScale;	// +0x94, named and archived by 0x00421549
	// HYPOTHESIS: the strength, the constructor's second argument (0x0042135f).
	int field_0x98;
	char field_0x9c[0x4];
};

class tEntity_HellboreSeeker : public tEntity_Seeker
{
public:
	virtual void vfunction5();
};

// RTTI: base tEntity_Seeker. The factory 0x00421855 allocates 0x290 bytes and calls the
// constructor. HYPOTHESIS: only the size is known; the members are not placed.
class tEntity_DriftingSeeker : public tEntity_Seeker
{
public:
	tEntity_DriftingSeeker();
	virtual void vfunction6(float aValue);
	virtual void vfunction11(tSFCStream &s, int32u mode);
	// HYPOTHESIS: the entity kind, as in tEntity_Seeker; the drifting seeker answers 0xe.
	virtual int vfunction18();
	virtual void vfunction22(unsigned aIndex, void *aRecord);
	virtual char vfunction67(int, int, int, int, char, int *, char, float);
	// Slot 71, the first this class adds (0x004205ad).
	virtual void vfunction72();

	// HYPOTHESIS: two floats; slot 71 scales them into the Z and Y turn angles (0x004205ad).
	float field_0x288;
	float field_0x28c;
};

typedef char tEntity_DriftingSeeker_size_is_0x290[ sizeof( tEntity_DriftingSeeker ) == 0x290 ? 1 : -1 ];

#endif	// tEntity_Seeker_h
