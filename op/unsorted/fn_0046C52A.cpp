// Unit:      unsorted/fn_0046C52A.cpp
// Functions: 0x0046c52a to 0x0046c678, 4 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_004D3143.h"
#include "unsorted/tValueBase.h"

// HYPOTHESIS: a member function of an unidentified class whose word at +0x4 is the name a value
// object is bound to; it unbinds the name and deletes the object.
// MATCH-ONLY: written __fastcall on the object's words, since the exe gives no class for it.
// FUNCTION: STARFLEETOP 0x0046c678
void __fastcall fn_0046c678( const char **object )
{
	delete fn_004d35bf( object[1], false );
}
