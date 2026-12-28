//	tEntity_Weapons.h: the weapon entities derived from tEntity_Weapon.
// Evidence:  class (RTTI: tEntity_ESG; original file unknown)

#ifndef tEntity_Weapons_h
#define tEntity_Weapons_h 1

#include "unsorted/tEntity_Weapon.h"

// HYPOTHESIS: the size is 0x260, from the factory 0x004217aa; only the members the
// constructor (0x0041dbc5) writes are placed.
class tEntity_ESG : public tEntity_Weapon
{
public:
	tEntity_ESG();
	virtual ~tEntity_ESG();

	// Overrides tEntity's slot 3 (0x0041dea0).
	virtual void vfunction3();

	// Overrides tEntity_Weapon's stream archive slot (0x0041dd82).
	virtual void vfunction11(tSFCStream &s, int32u mode);

	// Overrides tEntity_Weapon's slot 5; 0x0041dc7c.
	virtual void vfunction5();

	// Overrides tEntity's slot 18; 0x0041dbf0 returns 0xb.
	virtual int vfunction18();

	// Overrides tEntity's slot 20 (the count); 0x0042167b returns 1.
	virtual int vfunction21();
	// Overrides tEntity's slot 21 (0x0041df7a).
	virtual void vfunction22(unsigned aIndex, void *aRecord);

	// Overrides tPhysicalEntity's slot with an empty body (0x0041dbed only returns).
	virtual void vfunction26(short a1, int a2, int a3, int a4, int a5);

	// HYPOTHESIS: slots 69 to 71 are new in this class (tEntity_Weapon has 69); 0x0041dc7c calls
	// slot 71 (offset 0x11c).
	// HYPOTHESIS: slot 69 takes seven stack arguments (0x0041dccf, ret 0x1c) and passes the first
	// six to tEntity_Weapon's vfunction67; the last is not read, but 0x00418430 passes a float.
#ifdef TENTITY_ESG_SLOT69_TAKES_FLOAT	// MATCH-ONLY: 0x00418430 passes a float last; the claimed body (0x0041dccf) does not read it
	virtual char vfunction70(int a1, int a2, int a3, char a4, int *a5, char a6, float a7);
#else
	virtual char vfunction70(int a1, int a2, int a3, char a4, int *a5, char a6, float a7);
#endif
	virtual void vfunction71();
	virtual void vfunction72();

	// 0x0041dea0 stores the float at +0x248 and compares it with the float at +0x25c.
	float field_0x248;
	char field_0x24c[0x8];
	int field_0x254;
	char field_0x258;
	char field_0x259[0x3];
	float field_0x25c;
};

typedef char tEntity_ESG_size_is_0x260[ sizeof( tEntity_ESG ) == 0x260 ? 1 : -1 ];

// RTTI: base tEntity_Weapon. The factory 0x00421740 allocates 0x268 bytes and calls the
// constructor 0x0041ca85. HYPOTHESIS: only the size is known; the members are not placed.
class tEntity_DirectFire : public tEntity_Weapon
{
public:
	tEntity_DirectFire();
	virtual ~tEntity_DirectFire();

	// Overrides tEntity's slot 3 (0x0041cf1d).
	virtual void vfunction3();
	// Overrides tEntity_Weapon's slot 11 (0x0041cb67).
	virtual void vfunction11(tSFCStream &s, int32u mode);
	// Overrides tEntity's slot 18; 0x0041cae2 returns 9.
	virtual int vfunction18();

	// Overrides tEntity's slot 20 (0x0041d280).
	virtual int vfunction21();
	// Overrides tEntity's slot 21 (0x0041d2ab).
	virtual void vfunction22(unsigned aIndex, void *aRecord);

	// HYPOTHESIS: chooses the point of the target (+0x1f8) the shot hits. The symbol table names no
	// class for it; it writes this class's members up to +0x258.
	void fn_0041cd78();

	// HYPOTHESIS: starts the explosion trait on the ship hit; 0x0041cf1d calls it on this with the
	// ship, the point at +0x1f8, the damage and the angle at +0x258.
	void fn_0041cd31(tEntity *aShip, const tPoint3 &aPoint, int aDamage, tAngle aAngle);

	// Streamed as "fHitShip" by 0x0041cb67.
	unsigned char field_0x248;
	// HYPOTHESIS: a flag; 0x0041cd78 sets it when the shield facing the shot is up.
	bool field_0x249;
	// The point of the target the effect was last drawn to (0x0041cf1d).
	tPoint3 field_0x24a;
	// HYPOTHESIS: a flag 0x0041cd78 sets first.
	bool field_0x256;
	char field_0x257;
	// HYPOTHESIS: the angle from the target to the firing entity (0x0041cd78).
	tAngle field_0x258;
	char field_0x25a[0x260 - 0x25a];
	// The clock when 0x0041cf1d stored the point at +0x24a.
	double field_0x260;
};

typedef char tEntity_DirectFire_size_is_0x268[ sizeof( tEntity_DirectFire ) == 0x268 ? 1 : -1 ];

// RTTI: base tEntity_Weapon. The factory 0x00421775 allocates 0x2b8 bytes and calls the
// constructor 0x0041d3a1, which gives the members placed here.
class tEntity_PPDFire : public tEntity_Weapon
{
public:
	tEntity_PPDFire();
	virtual ~tEntity_PPDFire();

	// Overrides tEntity's slot 3 (0x0041d6bf).
	virtual void vfunction3();

	// Overrides tEntity_Weapon's stream archive slot (0x0041d5be).
	virtual void vfunction11(tSFCStream &s, int32u mode);

	// Overrides tEntity's slot 18; 0x0041d4bb returns 0xa.
	virtual int vfunction18();

	// Overrides tEntity's slot 20 (the count); 0x0041d5f9 returns 2.
	virtual int vfunction21();
	// Overrides tEntity's slot 21 (0x0041d5fd).
	virtual void vfunction22(unsigned aIndex, void *aRecord);

	// HYPOTHESIS: a flag; the constructor clears the byte.
	bool field_0x248;
	char field_0x249[0x3];
	tMatrix field_0x24c;
	// HYPOTHESIS: two random offsets, chosen by the constructor.
	float field_0x290;
	float field_0x294;
	char field_0x298[0x4];
	// HYPOTHESIS: seven 4-byte members the constructor clears; integers or pointers.
	int field_0x29c;
	int field_0x2a0;
	int field_0x2a4;
	int field_0x2a8;
	int field_0x2ac;
	int field_0x2b0;
	int field_0x2b4;
};

typedef char tEntity_PPDFire_size_is_0x2b8[ sizeof( tEntity_PPDFire ) == 0x2b8 ? 1 : -1 ];

#endif	// tEntity_Weapons_h
