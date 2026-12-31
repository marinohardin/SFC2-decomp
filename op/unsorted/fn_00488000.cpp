#include "Tiger/tstring.h"
#include "unsorted/fn_004881a9_Object.h"

extern "C" int atexit(void (*func)(void));

// MATCH-ONLY: the initializer list is a macro because tools/manifest.py reads a global's
// definition only as one line without braces.
#define RACE_NAMES_00915908 { \
	"Federation", \
	"Klingon", \
	"Romulan", \
	"Lyran", \
	"Hydran", \
	"Gorn", \
	"ISC", \
	"Mirak", \
	"Orion", \
	"Korgath", \
	"Prime", \
	"TigerHeart", \
	"BeastRaiders", \
	"Syndicate", \
	"WyldeFire", \
	"Camboro", \
	"LDR", \
	"WYN", \
	"Jindarian" }

// HYPOTHESIS: the names of the races and cartels. The initializer builds 19, though the loops that
// read the table (0x004886b0, 0x004886e0) go up to 21.
// FUNCTION: STARFLEETOP 0x0048806b
tString g_00915908[19] = RACE_NAMES_00915908;

// HYPOTHESIS: the atexit registration of a global; fn_00488195 is the destructor VC6 generates for it, claimed below.
void fn_00488195();

// FUNCTION: STARFLEETOP 0x00488189
void fn_00488189()
{
	atexit(fn_00488195);
}

// MATCH-ONLY: the atexit destructor of g_00915908, which VC6 generates with no source line;
// fn_00488189 passes its address as fn_00488195.
// FUNCTION: STARFLEETOP 0x00488195 _$E3




// FUNCTION: STARFLEETOP 0x004881a9
bool fn_004881a9_Object::fn_004881a9(const fn_004881a9_Object& other) const
{
    return field_4 < other.field_4;
}
