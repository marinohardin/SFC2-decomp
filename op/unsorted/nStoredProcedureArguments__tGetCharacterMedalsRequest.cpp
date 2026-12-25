//	nStoredProcedureArguments__tGetCharacterMedalsRequest.cpp
//
//	Name from the exe's RTTI (.?AVtGetCharacterMedalsRequest@nStoredProcedureArguments@@).
//
// Unit:      unsorted/nStoredProcedureArguments__tGetCharacterMedalsRequest.cpp
// Functions: 0x00552d8c to 0x00552e14, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nStoredProcedureArguments__tGetCharacterMedalsRequest.h"

// FUNCTION: STARFLEETOP 0x00552d8c
nStoredProcedureArguments::tGetCharacterMedalsRequest::tGetCharacterMedalsRequest()
{
}

// FUNCTION: STARFLEETOP 0x00552dc3 ??_GtGetCharacterMedalsRequest@nStoredProcedureArguments@@UAEPAXI@Z

// The implicit destructor, emitted with the vftable the constructor above stores.
// FUNCTION: STARFLEETOP 0x00552ddf ??1tGetCharacterMedalsRequest@nStoredProcedureArguments@@UAE@XZ

// FUNCTION: STARFLEETOP 0x00552e14
nStoredProcedureArguments::tGetCharacterMedalsRequest::tGetCharacterMedalsRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, const nDatabase::tID& id )
	: tRequestWithResponse( replyAddress, param_2 ), field_18( id )
{
}
