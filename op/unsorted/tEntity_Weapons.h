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

	// Overrides tEntity_Weapon's stream archive slot (0x0041dd82).
	virtual void vfunction11(tSFCStream &s, int32u mode);

	// Overrides tEntity's slot 18; 0x0041dbf0 returns 0xb.
	virtual int vfunction18();

	// Overrides tEntity's slot 20 (the count); 0x0042167b returns 1.
	virtual int vfunction21();

	// Overrides tPhysicalEntity's slot with an empty body (0x0041dbed only returns).
	virtual void vfunction26(short a1, int a2, int a3, int a4, int a5);

	char field_0x248[0xc];
	int field_0x254;
	char field_0x258;
	char field_0x259[0x7];
};

typedef char tEntity_ESG_size_is_0x260[ sizeof( tEntity_ESG ) == 0x260 ? 1 : -1 ];

#endif	// tEntity_Weapons_h
