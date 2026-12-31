// Unit:      unsorted/tLogMessage.cpp
// Functions: 0x0060cd2b to 0x0060cd90, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Tiger/tstring.h"

#include "unsorted/tLogMessage.h"	// the class; empty lines keep the line numbers














#include "Tiger/tvectormath.h"

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of the matrix below; its destructor is the empty one at
// 0x004bd431.
// FUNCTION: STARFLEETOP 0x0060cd08
void fn_0060cd08()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: the object is a tMatrix, from the call to mIdentity and the flag stored at +0x41.
// FUNCTION: STARFLEETOP 0x0060cd19
tMatrix g_00c3a860;

// The symbol table lists this address as a destructor; the code constructs the object (it sets the
// vftable, constructs field_14 and returns this).
// FUNCTION: STARFLEETOP 0x0060cd2b
tLogMessage::tLogMessage()
{
	field_04 = field_08 = 0;
	field_14 = "";
}

// FUNCTION: STARFLEETOP 0x0060cd74
// FUNCTION: STARFLEETOP 0x0060cd90
tLogMessage::~tLogMessage()
{
	if (field_08)
		field_08->field_04 = field_04;
	if (field_04)
		field_04->field_08 = field_08;
}
