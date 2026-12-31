// Unit:      unsorted/fn_00565653.cpp
// Functions: 0x00565653 to 0x00565653, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nStoredProcedureArguments__tMetaMapHexRequest.h"

// MATCH-ONLY: never called; the implicit copy constructor makes this unit emit the vftable,
// and with it the deleting destructor. The class's destructor is implicit.
nStoredProcedureArguments::tMetaMapHexRequest::tMetaMapHexResponse* fn_00565653_use( const nStoredProcedureArguments::tMetaMapHexRequest::tMetaMapHexResponse& response )
{
	return new nStoredProcedureArguments::tMetaMapHexRequest::tMetaMapHexResponse( response );
}

// FUNCTION: STARFLEETOP 0x00565653 ??_GtMetaMapHexResponse@tMetaMapHexRequest@nStoredProcedureArguments@@UAEPAXI@Z
