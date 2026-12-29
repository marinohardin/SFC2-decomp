#include "unsorted/tValueBase.h"

// MATCH-ONLY: inline, as unsorted/fn_0049F000.cpp needs the body and defines it so too.
// FUNCTION: STARFLEETOP 0x00436612
inline tMinMaxFloat::tMinMaxFloat()
{
	m1c = 1.0f;
	m18 = 0.0f;
	m20 = 0.0f;
}

// MATCH-ONLY: never called; makes VC6 emit the constructor above out of line.
#pragma inline_depth( 0 )
tMinMaxFloat *fn_00436612_use()
{
	return new tMinMaxFloat;
}
#pragma inline_depth()
