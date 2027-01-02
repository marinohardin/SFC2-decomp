// Unit:      unsorted/fn_004D6DA8.cpp
// Functions: 0x004d6da8 to 0x004d6dfd, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tTransporterButton.h"

// FUNCTION: STARFLEETOP 0x004d6da8
tTransporterButton* fn_004d6da8()
{
	return new tTransporterButton;
}

// FUNCTION: STARFLEETOP 0x004d6dfd
inline tVarImageBtn::~tVarImageBtn()
{
}

// MATCH-ONLY: never called; the call kept out of line makes VC6 emit the destructor, which is inline
// here as in the unit that expands it (TVARIMAGEBTN_INLINE_DESTRUCTOR in tVarImageBtn.h). The pragma
// stays on, for the button's own destructor calls it too.
#pragma inline_depth( 0 )
void fn_emit_004d6dfd( tVarImageBtn* p )
{
	p->tVarImageBtn::~tVarImageBtn();
}
