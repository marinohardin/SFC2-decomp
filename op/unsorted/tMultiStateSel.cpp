// Unit:      unsorted/tMultiStateSel.cpp
// Functions: 0x004c974c to 0x004c980d, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tMultiStateSel.h"

// FUNCTION: STARFLEETOP 0x004c974c
// FUNCTION: STARFLEETOP 0x004c9768
tMultiStateSel::~tMultiStateSel()
{
}

// HYPOTHESIS: the click handler (slot 43): toggles the selection and shows its state.
// FUNCTION: STARFLEETOP 0x004c980d
void tMultiStateSel::vfunction43( tPoint pt )
{
	field_17c = !field_17c;
	field_70 = field_180;
	if ( field_17c )
		field_70++;
	vfunction42();
	fn_0045f4c2();
}
