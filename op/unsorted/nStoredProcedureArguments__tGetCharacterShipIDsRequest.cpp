//	nStoredProcedureArguments__tGetCharacterShipIDsRequest.cpp
//
//	Name from the exe's RTTI (.?AVtGetCharacterShipIDsRequest@nStoredProcedureArguments@@).
//
// Unit:      unsorted/nStoredProcedureArguments__tGetCharacterShipIDsRequest.cpp
// Functions: 0x005535ba to 0x00553642, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nStoredProcedureArguments__tGetCharacterShipIDsRequest.h"

// FUNCTION: STARFLEETOP 0x005535ba
nStoredProcedureArguments::tGetCharacterShipIDsRequest::tGetCharacterShipIDsRequest()
{
}

// FUNCTION: STARFLEETOP 0x005535f1 ??_GtGetCharacterShipIDsRequest@nStoredProcedureArguments@@UAEPAXI@Z

// The implicit destructor, emitted with the vftable the constructor above stores.
// FUNCTION: STARFLEETOP 0x0055360d ??1tGetCharacterShipIDsRequest@nStoredProcedureArguments@@UAE@XZ

// FUNCTION: STARFLEETOP 0x00553642
nStoredProcedureArguments::tGetCharacterShipIDsRequest::tGetCharacterShipIDsRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, const nDatabase::tID& id )
	: tRequestWithResponse( replyAddress, param_2 ), field_18( id )
{
}
