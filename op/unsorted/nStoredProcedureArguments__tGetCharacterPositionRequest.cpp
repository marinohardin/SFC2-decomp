//	nStoredProcedureArguments__tGetCharacterPositionRequest.cpp
//
//	Name from the exe's RTTI (.?AVtGetCharacterPositionRequest@nStoredProcedureArguments@@).
//
// Unit:      unsorted/nStoredProcedureArguments__tGetCharacterPositionRequest.cpp
// Functions: 0x005531b8 to 0x00553240, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nStoredProcedureArguments__tGetCharacterPositionRequest.h"

// FUNCTION: STARFLEETOP 0x005531b8
nStoredProcedureArguments::tGetCharacterPositionRequest::tGetCharacterPositionRequest()
{
}

// FUNCTION: STARFLEETOP 0x005531ef ??_GtGetCharacterPositionRequest@nStoredProcedureArguments@@UAEPAXI@Z

// The implicit destructor, emitted with the vftable the constructor above stores.
// FUNCTION: STARFLEETOP 0x0055320b ??1tGetCharacterPositionRequest@nStoredProcedureArguments@@UAE@XZ

// FUNCTION: STARFLEETOP 0x00553240
nStoredProcedureArguments::tGetCharacterPositionRequest::tGetCharacterPositionRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, const nDatabase::tID& id )
	: tRequestWithResponse( replyAddress, param_2 ), field_18( id )
{
}
