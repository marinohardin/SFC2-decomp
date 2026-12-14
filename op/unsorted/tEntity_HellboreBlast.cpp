#include "unsorted/tEntity_Seeker.h"
#include "unsorted/tFx_Base.h"

void fn_0040ed22(tSFCStream &s, unsigned char mode);
void fn_0040ecfd(char *aTitle, tSFCStream &s, unsigned char mode);
void fn_0040e689(tSFCStream &s);
void fn_0040ec85(int aSize, void *aValue, tSFCStream &s, unsigned char mode, char *aText);
void fn_0040eb35(float *aValue, tSFCStream &s, unsigned char mode, char *aText);
void fn_0040e691(tSFCStream &s);

// FUNCTION: STARFLEETOP 0x004214be
int tEntity_HellboreBlast::vfunction18()
{
	return 8;
}

// FUNCTION: STARFLEETOP 0x004214c2
// FUNCTION: STARFLEETOP 0x004214de
tEntity_HellboreBlast::~tEntity_HellboreBlast()
{
	if (field_0x90)
	{
		field_0x90->vfunction10();
		field_0x90 = 0;
	}
}

// FUNCTION: STARFLEETOP 0x0042152b
void tEntity_HellboreBlast::vfunction5()
{
	if (field_0x90)
		field_0x90->vfunction11();
	if (fIsAlive)
		fIsAlive = 0;
}

// FUNCTION: STARFLEETOP 0x00421549
void tEntity_HellboreBlast::vfunction11(tSFCStream &s, int32u mode)
{
	tEntity::vfunction11(s, mode);
	fn_0040ed22(s, mode);
	fn_0040ecfd("Entity HellboreBlast:", s, mode);
	fn_0040e689(s);
	fn_0040ec85(8, &fBirthTime, s, mode, "fBirthTime");
	fn_0040eb35(&fScale, s, mode, "fScale");
	fn_0040e691(s);
}
