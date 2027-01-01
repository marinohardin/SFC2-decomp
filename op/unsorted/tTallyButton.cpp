// Unit:      unsorted/tTallyButton.cpp
// Functions: 0x004ca357 to 0x004ca390, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tTallyButton.h"

// MATCH-ONLY: never called; constructing one makes VC6 emit the class's vftable and with it the
// deleting destructor here.
tTallyButton *fn_emit_004ca357()
{
	return new tTallyButton;
}

// The implicit destructor is the 5-byte jump 0x004c8eee to tValueBtn's.
// FUNCTION: STARFLEETOP 0x004c8eee ??1tTallyButton@@UAE@XZ

// FUNCTION: STARFLEETOP 0x004ca357 ??_GtTallyButton@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x004ca373
void tTallyButton::vfunction15( bool hidden )
{
	field_17c = hidden;
	if( hidden )
		vfunction18();
	else
		fn_0067ce90();
}

// FUNCTION: STARFLEETOP 0x004ca390
void tTallyButton::vfunction8( const tRect *area )
{
	if( !field_17c )
		tObjBase::vfunction8( area );
}
