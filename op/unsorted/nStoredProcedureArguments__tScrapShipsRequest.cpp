// Unit:      unsorted/nStoredProcedureArguments__tScrapShipsRequest.cpp
// Functions: 0x0055771c to 0x0055773a, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Meta/Servers/Economy/AsyncEconomyProcedures/nStoredProcedureArguments__tScrapShipsRequest.h"

// FUNCTION: STARFLEETOP 0x0055771c
nStoredProcedureArguments::tScrapShipsRequest::tScrapShipsRequest()
	: field_1c( 1 )
{
}

// HYPOTHESIS: the original takes a second argument (it returns with ret 8) and hands it to
// tRequestWithResponse's constructor where this passes 0. The symbol table and the caller
// 0x005a71c4 have the one-argument form, in which fn_00719490 takes that value instead; with
// the reply address and an int32 passed through, this body is the original's bytes.
// FUNCTION: STARFLEETOP 0x0055773a
nStoredProcedureArguments::tScrapShipsRequest::tScrapShipsRequest( tSmartPtr<nSwitch::tAddress> replyAddress )
	: nSwitch::tRequestWithResponse( replyAddress, 0 )
	, field_18( 0 )
	, field_1c( 1 )
{
}
