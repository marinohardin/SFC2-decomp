// Unit:      unsorted/fn_004BF505.cpp
// Functions: 0x004bf505 to 0x004bf5c8, 7 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include <map>
#include "Tiger/tstring.h"
#include "unsorted/fn_00571a58_owner.h"

// tActionBase and tEventAction are in unsorted/tActionBase.h; empty lines keep the line numbers.
#include "unsorted/tActionBase.h"
#include "unsorted/fn_00483c15_insert.h"




















#include "unsorted/fn_004bf53c_owner.h"






#include <stdlib.h>

void fn_004bd431();

// HYPOTHESIS: the exit registration VC6 writes for a global object with an empty destructor
// (0x004bd431); the object has no other claimed piece, so it is written as a function.
// FUNCTION: STARFLEETOP 0x004bf4f9
void fn_004bf4f9()
{
	atexit( fn_004bd431 );
}

// FUNCTION: STARFLEETOP 0x004bf53c
void fn_004bf53c_owner::fn_004bf53c(long param_1, const char *param_2, long param_3)
{
	tEventAction *pAction = new tEventAction(m28);
	pAction->m20 = param_1;
	pAction->m24 = param_3;
	Append(pAction);
	m04[param_2] = pAction;
}

// FUNCTION: STARFLEETOP 0x004bf5c8
tEventAction::tEventAction(long param_1)
{
	m1c = param_1;
	m18 = 0;
	m20 = 0;
	m24 = 0;
}
