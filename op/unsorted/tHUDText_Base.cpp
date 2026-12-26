#include "unsorted/tHUDText_Base.h"

// The class and its destructor are in unsorted/tHUDText_Base.h.

// MATCH-ONLY: exists only to make this unit emit the destructor and the vftable (0x0050a3a9,
// 0x0050a3b0); not a function of the original.
#pragma inline_depth( 0 )	// MATCH-ONLY: the call keeps the destructor's out-of-line copy
void fn_emit_0050a3a9( tHUDText_Base* text )
{
	text->tHUDText_Base::~tHUDText_Base();
}
#pragma inline_depth()
