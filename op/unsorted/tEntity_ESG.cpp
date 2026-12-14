#include "unsorted/tEntity_Weapons.h"

// HYPOTHESIS: the stream archive helpers; see Source/entity/entity_physical.cpp.
void fn_0040ed22(tSFCStream &s, unsigned char mode);
void fn_0040ecfd(char *aTitle, tSFCStream &s, unsigned char mode);
void fn_0040e689(tSFCStream &s);
void fn_0040e691(tSFCStream &s);

// FUNCTION: STARFLEETOP 0x0041dbc5
tEntity_ESG::tEntity_ESG()
{
	fClassification |= 0x40;
	fProperties |= 5;
	field_0x254 = 0;
	field_0x258 = 0;
}

// FUNCTION: STARFLEETOP 0x0041dbed
void tEntity_ESG::vfunction26(short a1, int a2, int a3, int a4, int a5)
{
}

// FUNCTION: STARFLEETOP 0x0041dbf0
int tEntity_ESG::vfunction18()
{
	return 0xb;
}

// FUNCTION: STARFLEETOP 0x0041dd82
void tEntity_ESG::vfunction11(tSFCStream &s, int32u mode)
{
	tEntity_Weapon::vfunction11(s, mode);
	fn_0040ed22(s, mode);
	fn_0040ecfd("Entity ESG:", s, mode);
	fn_0040e689(s);
	fn_0040e691(s);
}

// FUNCTION: STARFLEETOP 0x0042167b
int tEntity_ESG::vfunction21()
{
	return 1;
}
