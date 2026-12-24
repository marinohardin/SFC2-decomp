// Unit:      unsorted/fn_0059A9E2.cpp
// Functions: 0x0059a9e2 to 0x0059afaf, 15 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_0059af50_owner.h"

// FUNCTION: STARFLEETOP 0x0059aeec
void fn_0059af50_owner::fn_0059aeec( nAsyncCharacterProcedures::tGetLoggedOnAICharactersAnyForUpdate** out )
{
	tOptex::tGuard guard( &fAccess );
	*out = new nAsyncCharacterProcedures::tGetLoggedOnAICharactersAnyForUpdate( this );
}

// FUNCTION: STARFLEETOP 0x0059af50
void fn_0059af50_owner::fn_0059af50( nAsyncCharacterProcedures::tAwardMedal** out )
{
	tOptex::tGuard guard( &fAccess );
	*out = new nAsyncCharacterProcedures::tAwardMedal();
}

// FUNCTION: STARFLEETOP 0x0059afaf
void fn_0059af50_owner::fn_0059afaf( nAsyncCharacterProcedures::tMoveToNearestBase** out )
{
	tOptex::tGuard guard( &fAccess );
	*out = new nAsyncCharacterProcedures::tMoveToNearestBase();
}
