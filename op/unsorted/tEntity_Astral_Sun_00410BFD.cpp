// Unit:      unsorted/tEntity_Astral_Sun_00410BFD.cpp
// Functions: 0x00410bfd to 0x00410c3c, 3 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Source/entity/entity_physical.h"

// The class, on its base tEntity_Astral (whose destructor is 0x00410c58, with an inline
// constructor), is in unsorted/tEntity_Astral_Sun.h; empty lines keep the line numbers.
#include "unsorted/tEntity_Astral_Sun.h"
#include "unsorted/fn_0040ce21_type.h"













#include <stdlib.h>
#include "Tiger/tvectormath.h"
#include "unsorted/tEntity_Astral_Edge_O_Space.h"

void fn_004bd431();

// HYPOTHESIS: the exit registration VC6 writes for a global object with an empty destructor
// (the lone `ret` at 0x004bd431). Written as a function: the object's empty initializer has no
// address of its own, so the definition cannot carry the claim.
// FUNCTION: STARFLEETOP 0x00410b9e
void fn_00410b9e()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: a global matrix (identity, 3x4); its name is not known.
// FUNCTION: STARFLEETOP 0x00410baf
tMatrix gMatrix_008e08c8;

// MATCH-ONLY: the initial value is a macro because the manifest tool reads a global's definition
// only when its line holds no parenthesis.
#define ZERO_CORNER tPoint3( 0.0f, 0.0f, 0.0f )

// HYPOTHESIS: a corner's position (see tEntity_Astral_Edge_O_Space.h), zero at startup.
// FUNCTION: STARFLEETOP 0x00410bc6
tPoint3 g_008e08b8 = ZERO_CORNER;

// HYPOTHESIS: the other corner's position, zero at startup.
// FUNCTION: STARFLEETOP 0x00410be4
tPoint3 g_008e08a8 = ZERO_CORNER;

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

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x00410dc0 _$E12
