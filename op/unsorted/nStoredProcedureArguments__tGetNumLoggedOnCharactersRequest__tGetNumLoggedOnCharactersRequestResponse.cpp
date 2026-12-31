// Unit:      unsorted/nStoredProcedureArguments__tGetNumLoggedOnCharactersRequest__tGetNumLoggedOnCharactersRequestResponse.cpp
// Functions: 0x005551ff to 0x00555213, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Meta/Servers/Economy/AsyncEconomyProcedures/nStoredProcedureArguments__tGetNumLoggedOnCharactersRequest.h"
#include "unsorted/nStoredProcedureArguments__tGetNumLoggedOnCharactersRequest__tGetNumLoggedOnCharactersRequestResponse.h"

// The class is in the header included above; empty lines keep the line numbers.

#include "unsorted/fn_004bd431_Object.h"
// HYPOTHESIS: a global object that nothing else refers to; its name is not known.
// FUNCTION: STARFLEETOP 0x005551f3 _$E17
fn_004bd431_Object g_005551f3_object;





// FUNCTION: STARFLEETOP 0x005551ff
nStoredProcedureArguments::tGetNumLoggedOnCharactersRequest::tGetNumLoggedOnCharactersRequestResponse::tGetNumLoggedOnCharactersRequestResponse()
	: tResponse( 0 )
{
}

// FUNCTION: STARFLEETOP 0x00555213
nStoredProcedureArguments::tGetNumLoggedOnCharactersRequest::tGetNumLoggedOnCharactersRequestResponse::tGetNumLoggedOnCharactersRequestResponse( int32 param_1, int32 param_2 )
	: tResponse( param_1 ),
	  m_10( param_2 )
{
}
