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

// FUNCTION: STARFLEETOP 0x0055773a
nStoredProcedureArguments::tScrapShipsRequest::tScrapShipsRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2 )
	: nSwitch::tRequestWithResponse( replyAddress, param_2 )
	, field_18( 0 )
	, field_1c( 1 )
{
}
