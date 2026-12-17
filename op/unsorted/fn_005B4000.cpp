// Unit:      unsorted/fn_005B4000.cpp
// Functions: 0x005b40e8 to 0x005b41fa, 5 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#include "unsorted/nAsyncMapProcedures__tTakeCensus.h"
#include "unsorted/nAsyncMapProcedures__tTurnBreak.h"
#include "unsorted/fn_0042b0fd_owner.h"

// HYPOTHESIS: a member of tTakeCensus: it reads the character vector at 0x64, the ID vector
// at 0x98 and the pointer at 0x44 of that class's layout. It collects the IDs of the
// characters whose test at 0x00543400 is true and hands them to the object at 0x44.
// FUNCTION: STARFLEETOP 0x005b4142
void nAsyncMapProcedures::tTakeCensus::fn_005b4142()
{
	fn_0042b0fd_owner& ids = (fn_0042b0fd_owner&)field_98;
	ids.clear();
	for( tServCharacter* it = field_64.begin(); it != field_64.end(); ++it )
	{
		if( it->fn_00543400() )
			ids.fn_0042add2( it->GetID() );
	}
	field_44->fn_005bb86e( &field_98 );
}
