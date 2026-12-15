#include "unsorted/nStoredProcedureArguments__tRequestEmpireStatus__tRequestEmpireStatusResponse.h"
#include "Common/DataStore/DataStoreOutput.h"

// FUNCTION: STARFLEETOP 0x0054ed9c
nStoredProcedureArguments::tRequestEmpireStatus::tRequestEmpireStatusResponse::tRequestEmpireStatusResponse()
	: nSwitch::tResponse( 0 )
{
	field_10 = 0;
}

// FUNCTION: STARFLEETOP 0x0054edb4
// FUNCTION: STARFLEETOP 0x0054edd0
nStoredProcedureArguments::tRequestEmpireStatus::tRequestEmpireStatusResponse::~tRequestEmpireStatusResponse()
{
}

// FUNCTION: STARFLEETOP 0x00555232
// HYPOTHESIS: the original first calls tResponse's stream-out slot (0x00725bf0), which the shared header does not declare yet.
void nStoredProcedureArguments::tRequestEmpireStatus::tRequestEmpireStatusResponse::StreamOut( nDataStore::tOutput& output ) const
{
	output << field_10;
}
