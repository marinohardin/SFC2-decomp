#define TPOINT3_OUT_OF_CLASS_CONSTRUCTOR	// MATCH-ONLY: this unit holds the constructor's claim
#include "unsorted/tEntity_Weapon.h"

// FUNCTION: STARFLEETOP 0x0041c1ef
tEntity_Weapon::tEntity_Weapon()
{
	fProperties |= 1;
	field_0x1c4 = -1;
	field_0x1e8 = 0.025f;
	fClassification |= 4;
	field_0x1d8 = 0;
	field_0x1f0 = 0;
	field_0x1f4 = 0;
	field_0x244 = 0;
	field_0x245 = 0;
}

// FUNCTION: STARFLEETOP 0x0041c23c
short tEntity_Weapon::vfunction66( char aValue )
{
	return 0;
}

// FUNCTION: STARFLEETOP 0x0041c242
tID tEntity_Weapon::vfunction68()
{
	return field_0x1c4;
}

// FUNCTION: STARFLEETOP 0x0041c249
int tEntity_Weapon::vfunction69()
{
	return field_0x1f0;
}

// FUNCTION: STARFLEETOP 0x0041c250
// MATCH-ONLY: spells out the compiler-generated deleting destructor, which no
// destructor definition here leads to.
void* tEntity_Weapon::scalar_deleting_destructor(unsigned char flags)
{
	this->fn_0041c26c();
	if (flags & 1)
		::operator delete(this);
	return this;
}

// MATCH-ONLY: never called; with inlining off it makes VC6 emit tPoint3's inline constructor, which
// 0x0042f230, 0x004ec2a9 and 0x004fe1f1 call to build the point they pass by value.
#pragma inline_depth( 0 )
void fn_0041c983_use( tPoint3 *aPoint )
{
	*aPoint = tPoint3( 0.0f, 0.0f, 0.0f );
}
#pragma inline_depth()

// The constructor (0x0041c983) is claimed in Tiger/tvectormath.h.






// HYPOTHESIS: the stream archive helpers; see Source/entity/entity_physical.cpp.
void fn_0040ed22(tSFCStream &s, unsigned char mode);
void fn_0040ecfd(char *aTitle, tSFCStream &s, unsigned char mode);
void fn_0040e689(tSFCStream &s);
void fn_0040ec85(int aSize, void *aValue, tSFCStream &s, unsigned char mode, char *aText);
void fn_0040e9df(long *aValue, tSFCStream &s, unsigned char mode, char *aText);
void fn_0040eb35(float *aValue, tSFCStream &s, unsigned char mode, char *aText);
void fn_0040eb6e(tPoint3 *aValue, tSFCStream &s, unsigned char mode, char *aText);
void fn_0040ec4c(double *aValue, tSFCStream &s, unsigned char mode, char *aText);
void fn_0040e691(tSFCStream &s);

// FUNCTION: STARFLEETOP 0x0041c99c
void tEntity_Weapon::vfunction5()
{
	char* p = (char*)&fIsAlive;
	if (*p != 0)
	{
		*p = 0;
	}
}

// FUNCTION: STARFLEETOP 0x0041c9a7
void tEntity_Weapon::vfunction11(tSFCStream &s, int32u mode)
{
	tPhysicalEntity::vfunction11(s, mode);
	fn_0040ed22(s, mode);
	fn_0040ecfd("Entity weapon:", s, mode);
	fn_0040e689(s);
	char *base = (char *)this;
	fn_0040ec85(4, base + 0x1bc, s, mode, "fWeaponType");
	fn_0040ec85(1, base + 0x1c0, s, mode, "fMode");
	fn_0040e9df((long *)(base + 0x1c4), s, mode, "fFromID");
	fn_0040eb35((float *)(base + 0x1c8), s, mode, "fMaxDamage");
	fn_0040eb6e((tPoint3 *)(base + 0x1cc), s, mode, "fOffset");
	fn_0040e9df((long *)(base + 0x1d8), s, mode, "fSpecialDamageFlags");
	fn_0040ec4c((double *)(base + 0x1e0), s, mode, "fBirthTime");
	fn_0040ec4c((double *)(base + 0x1e8), s, mode, "fMaxAge");
	fn_0040e691(s);
}