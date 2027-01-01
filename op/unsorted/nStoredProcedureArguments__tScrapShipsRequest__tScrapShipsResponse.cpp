// Unit:      unsorted/nStoredProcedureArguments__tScrapShipsRequest__tScrapShipsResponse.cpp
// Functions: 0x0055769f to 0x005576e7, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Meta/Servers/Economy/AsyncEconomyProcedures/nStoredProcedureArguments__tScrapShipsRequest__tScrapShipsResponse.h"

// MATCH-ONLY: declared only, so that the destructor is called out of line (0x0053d691).
template<> std::vector<nDatabase::tID>::~vector();

#include "unsorted/fn_004bd431_Object.h"

// HYPOTHESIS: a global object that nothing else refers to; its name is not known.
// FUNCTION: STARFLEETOP 0x00557693 _$E17
fn_004bd431_Object g_00557693_object;

// FUNCTION: STARFLEETOP 0x0055769f
nStoredProcedureArguments::tScrapShipsRequest::tScrapShipsResponse::tScrapShipsResponse( int32 param_1 )
	: tResponse( param_1 )
{
}

// MATCH-ONLY: never called; with inlining off it makes VC6 emit the implicit destructor.
typedef nStoredProcedureArguments::tScrapShipsRequest::tScrapShipsResponse fn_005576e7_Response;

#pragma inline_depth(0)
void fn_005576e7_use( fn_005576e7_Response* response )
{
	response->fn_005576e7_Response::~fn_005576e7_Response();
}
#pragma inline_depth()

// FUNCTION: STARFLEETOP 0x005576cb ??_GtScrapShipsResponse@tScrapShipsRequest@nStoredProcedureArguments@@UAEPAXI@Z

// The destructor is implicit: it stores no vtable pointer.
// FUNCTION: STARFLEETOP 0x005576e7 ??1tScrapShipsResponse@tScrapShipsRequest@nStoredProcedureArguments@@UAE@XZ
