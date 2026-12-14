#include "unsorted/tEntity_Weapons.h"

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
