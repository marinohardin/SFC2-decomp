// Unit:      unsorted/fn_0041BAB6.cpp
// Functions: 0x0041bab6 to 0x0041bab6, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tEntity_ShipPiece.h"
#include "unsorted/t3DVisual.h"

// FUNCTION: STARFLEETOP 0x0041bab6
tEntity *fn_0041bab6(t3DVisual *model, int index, tMatrix *matrix, int kind)
{
	if (model && index < model->vfunction21())
		return new tEntity_ShipPiece((tObject_00413a8d_arg *)model, index, *matrix, kind);
	return 0;
}

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the exit registration VC6 writes for a global object with an empty destructor
// (the lone `ret` at 0x004bd431). Written as a function: the object's empty initializer has no
// address of its own, so the definition cannot carry the claim.
// FUNCTION: STARFLEETOP 0x0041bb21
void fn_0041bb21()
{
	atexit(fn_004bd431);
}
