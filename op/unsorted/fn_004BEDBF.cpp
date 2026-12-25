// Unit:      unsorted/fn_004BEDBF.cpp
// Functions: 0x004bedbf to 0x004bedc4, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tMultiSelGroup.h"

// HYPOTHESIS: makes a multiple selection group.
// FUNCTION: STARFLEETOP 0x004bedc4
tMultiSelGroup *fn_004bedc4( void )
{
	return new tMultiSelGroup;
}

// The destructor is the implicit one, a jump to tVisGroup's.
// FUNCTION: STARFLEETOP 0x004bee05 ??_GtMultiSelGroup@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x004bee21 ??1tMultiSelGroup@@UAE@XZ
