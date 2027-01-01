// Unit:      unsorted/nAsyncEconomyProcedures__tTurnBreak.cpp
// Functions: 0x005a7bf7 to 0x005a7bf7, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Meta/Servers/Economy/AsyncEconomyProcedures/AsyncEconomyProcedures_TurnBreakProcedure.h"
#include "unsorted/fn_0054f4d9_owner.h"

// MATCH-ONLY: the cast names the class 0x0054f4d9 is claimed on.
// FUNCTION: STARFLEETOP 0x005a7bf7
void nAsyncEconomyProcedures::tTurnBreak::vfunction5()
{
	( (fn_0054f4d9_owner*)&field_9c )->fn_0054f4d9();
}

#include "unsorted/fn_004bd431_Object.h"
// HYPOTHESIS: a global object that nothing else refers to; its name is not known.
// FUNCTION: STARFLEETOP 0x005a7c17 _$E22
fn_004bd431_Object g_005a7c17_object;
