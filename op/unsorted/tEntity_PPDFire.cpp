//	tEntity_PPDFire.cpp: tEntity_PPDFire, a weapon entity.
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)

#include "unsorted/tEntity_Weapons.h"

void fn_0040ed22(tSFCStream &s, unsigned char mode);
void fn_0040ecfd(char *aTitle, tSFCStream &s, unsigned char mode);
void fn_0040e689(tSFCStream &s);
void fn_0040e691(tSFCStream &s);

// FUNCTION: STARFLEETOP 0x0041d4bb
int tEntity_PPDFire::vfunction18()
{
	return 10;
}

// FUNCTION: STARFLEETOP 0x0041d5be
void tEntity_PPDFire::vfunction11(tSFCStream &s, int32u mode)
{
	tEntity_Weapon::vfunction11(s, mode);
	fn_0040ed22(s, mode);
	fn_0040ecfd("Entity PPD Fire:", s, mode);
	fn_0040e689(s);
	fn_0040e691(s);
}

// FUNCTION: STARFLEETOP 0x0041d5f9
int tEntity_PPDFire::vfunction21()
{
	return 2;
}
