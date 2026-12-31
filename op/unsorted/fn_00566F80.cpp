// Unit:      unsorted/fn_00566F80.cpp
// Functions: 0x00566f80 to 0x00566f80, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nStoredProcedureArguments__tMetaMapHexUpdateRequest.h"

// MATCH-ONLY: never called; the implicit copy constructor makes this unit emit the vftable,
// and with it the deleting destructor. The class's destructor is implicit.
nStoredProcedureArguments::tMetaMapHexUpdateRequest::tMetaMapHexUpdateResponse* fn_00566f80_use( const nStoredProcedureArguments::tMetaMapHexUpdateRequest::tMetaMapHexUpdateResponse& response )
{
	return new nStoredProcedureArguments::tMetaMapHexUpdateRequest::tMetaMapHexUpdateResponse( response );
}

// FUNCTION: STARFLEETOP 0x00566f80 ??_GtMetaMapHexUpdateResponse@tMetaMapHexUpdateRequest@nStoredProcedureArguments@@UAEPAXI@Z
