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
