//	nStoredProcedureArguments__tGetCharacterRankRequest.cpp
//
//	Name from the exe's RTTI (.?AVtGetCharacterRankRequest@nStoredProcedureArguments@@).
//
// Unit:      unsorted/nStoredProcedureArguments__tGetCharacterRankRequest.cpp
// Functions: 0x00553420 to 0x005534a8, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nStoredProcedureArguments__tGetCharacterRankRequest.h"

// FUNCTION: STARFLEETOP 0x00553420
nStoredProcedureArguments::tGetCharacterRankRequest::tGetCharacterRankRequest()
{
}

// FUNCTION: STARFLEETOP 0x00553457 ??_GtGetCharacterRankRequest@nStoredProcedureArguments@@UAEPAXI@Z

// The implicit destructor, emitted with the vftable the constructor above stores.
// FUNCTION: STARFLEETOP 0x00553473 ??1tGetCharacterRankRequest@nStoredProcedureArguments@@UAE@XZ

// FUNCTION: STARFLEETOP 0x005534a8
nStoredProcedureArguments::tGetCharacterRankRequest::tGetCharacterRankRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, const nDatabase::tID& id )
	: tRequestWithResponse( replyAddress, param_2 ), field_18( id )
{
}
