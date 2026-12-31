// Unit:      unsorted/tEntity_Astral_Sun_00410BFD.cpp
// Functions: 0x00410bfd to 0x00410c3c, 3 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Source/entity/entity_physical.h"

// The class, on its base tEntity_Astral (whose destructor is 0x00410c58, with an inline
// constructor), is in unsorted/tEntity_Astral_Sun.h; empty lines keep the line numbers.
#include "unsorted/tEntity_Astral_Sun.h"
#include "unsorted/fn_0040ce21_type.h"













// FUNCTION: STARFLEETOP 0x00410bfd
tEntity_Astral_Sun::tEntity_Astral_Sun()
{
	field_0x1c8 = 0.0;
	fProperties |= 0xb;
	fClassification |= 0x10;
	field_0x1c0 = 0.0;
	field_0x1b4 = field_0x1b8 = 0x7d000;
}

// FUNCTION: STARFLEETOP 0x00410c38
int tEntity_Astral_Sun::vfunction18()
{
	return 0x16;
}

void fn_0040e689(tSFCStream &s);
void fn_0040e691(tSFCStream &s);
void fn_0040ed22(tSFCStream &s, unsigned char mode);
void fn_0040ecfd(char *aTitle, tSFCStream &s, unsigned char mode);
void fn_0040ec4c(double *aValue, tSFCStream &s, unsigned char mode, char *aText);

extern "C" char* __cdecl strcpy( char* aDest, const char* aSource );
tObject_00413a8d_arg *fn_0042f39a(const char *aName);

// The destructor is the compiler's.
// FUNCTION: STARFLEETOP 0x00410c3c ??_GtEntity_Astral_Sun@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x00410c58 ??1tEntity_Astral_Sun@@UAE@XZ

// FUNCTION: STARFLEETOP 0x00410c63
void tEntity_Astral_Sun::vfunction68(int a)
{
	strcpy((char *)&field_0x11c, "STAR");
	// HYPOTHESIS: the argument is the model's name; vfunction67 passes its own argument through.
	fn_00413a8d(fn_0042f39a((const char *)a));
}

// FUNCTION: STARFLEETOP 0x00410c8f
void tEntity_Astral_Sun::vfunction11(tSFCStream &s, int32u mode)
{
	fn_0040ed22(s, mode);
	fn_0040ecfd("EntitySun:", s, mode);
	fn_0040e689(s);
	fn_0040ec4c(&field_0x1c0, s, mode, "fLastCumTime");
	fn_0040ec4c(&field_0x1c8, s, mode, "fDamageAccumilator");
	fn_0040e691(s);
}

// FUNCTION: STARFLEETOP 0x00410d7e
void tEntity_Astral_Sun::vfunction67(tEntity_Astral *aOther)
{
	if (aOther != this)
	{
		static fn_0040ce21_type marker("We are the givers of light, feel my pain");
		tEntity_Astral_Sun::vfunction68((int)aOther);
	}
}
