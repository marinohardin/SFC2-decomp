//	nStoredProcedureArguments__tGetCharacterPrestigeRequest.cpp
//
//	Name from the exe's RTTI (.?AVtGetCharacterPrestigeRequest@nStoredProcedureArguments@@).
//
// Unit:      unsorted/nStoredProcedureArguments__tGetCharacterPrestigeRequest.cpp
// Functions: 0x005532ec to 0x00553374, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nStoredProcedureArguments__tGetCharacterPrestigeRequest.h"

// FUNCTION: STARFLEETOP 0x005532ec
nStoredProcedureArguments::tGetCharacterPrestigeRequest::tGetCharacterPrestigeRequest()
{
}

// FUNCTION: STARFLEETOP 0x00553323 ??_GtGetCharacterPrestigeRequest@nStoredProcedureArguments@@UAEPAXI@Z

// The implicit destructor, emitted with the vftable the constructor above stores.
// FUNCTION: STARFLEETOP 0x0055333f ??1tGetCharacterPrestigeRequest@nStoredProcedureArguments@@UAE@XZ

// FUNCTION: STARFLEETOP 0x00553374
nStoredProcedureArguments::tGetCharacterPrestigeRequest::tGetCharacterPrestigeRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, const nDatabase::tID& id )
	: tRequestWithResponse( replyAddress, param_2 ), field_18( id )
{
}
