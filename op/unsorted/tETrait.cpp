// Unit:      unsorted/tETrait.cpp
// Functions: 0x00520a35 to 0x00520a3c, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include <stdlib.h>
#include "unsorted/tETrait.h"

void fn_004bd431();

// MATCH-ONLY: never called; the call is kept out of line so that the unit emits the destructor,
// and with it the class's vftable and the deleting destructor.
#pragma inline_depth( 0 )
void fn_00520a3c_use(tETrait *p)
{
	p->tETrait::~tETrait();
}
#pragma inline_depth()

// FUNCTION: STARFLEETOP 0x00520a3c ??_GtETrait@@UAEPAXI@Z

// HYPOTHESIS: the atexit registration of a global whose empty destructor is folded to 0x004bd431;
// no code names the object or its class.
// FUNCTION: STARFLEETOP 0x00520a6e
void fn_00520a6e()
{
	atexit( fn_004bd431 );
}
