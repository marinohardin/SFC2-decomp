// unsorted/tThreadPart.cpp

#include "Tiger/tpart.h"

// tThreadPart is declared in Tiger/tpart.h; empty lines keep the line numbers.












// MATCH-ONLY: the original's destructor body is empty; the destructor and the deleting destructor are exact with it.
// FUNCTION: STARFLEETOP 0x004351a7
// FUNCTION: STARFLEETOP 0x0043519c
inline tThreadPart::~tThreadPart()
{
}

// MATCH-ONLY: never called; the call kept out of line makes VC6 emit the destructor, which is inline
// here as in the unit that expands it (TTHREADPART_INLINE_DESTRUCTOR in Tiger/tpart.h).
#pragma inline_depth( 0 )
void fn_emit_0043519c( tThreadPart* p )
{
	p->tThreadPart::~tThreadPart();
}
#pragma inline_depth()
