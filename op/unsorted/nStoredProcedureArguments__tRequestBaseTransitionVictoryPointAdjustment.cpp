// Unit:      unsorted/nStoredProcedureArguments__tRequestBaseTransitionVictoryPointAdjustment.cpp
// Functions: 0x0054e9c2 to 0x0054ead2, 6 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/DataStore/Streamable.h"
#include "unsorted/tHexPoint.h"

#include "unsorted/nStoredProcedureArguments__tRequestBaseTransitionVictoryPointAdjustment.h"
// The class is in the header above; empty lines keep the line numbers.
















#include <stdlib.h>

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose empty destructor is folded to 0x004bd431; nothing names it.
// FUNCTION: STARFLEETOP 0x0054e9b6
void fn_0054e9b6() { atexit( fn_004bd431 ); }

// FUNCTION: STARFLEETOP 0x0054e9c2
nStoredProcedureArguments::tRequestBaseTransitionVictoryPointAdjustment::tRequestBaseTransitionVictoryPointAdjustment()
{
}

// FUNCTION: STARFLEETOP 0x0054ea17
nStoredProcedureArguments::tRequestBaseTransitionVictoryPointAdjustment::tRequestBaseTransitionVictoryPointAdjustment( const tHexPoint& hex, int32 param_2, int32 param_3, int32 param_4 )
	: field_0c( hex ), field_20( param_2 ), field_24( param_3 ), field_28( param_4 )
{
}

// FUNCTION: STARFLEETOP 0x0054e9fb
// FUNCTION: STARFLEETOP 0x0054ea67
nStoredProcedureArguments::tRequestBaseTransitionVictoryPointAdjustment::~tRequestBaseTransitionVictoryPointAdjustment()
{
}

// FUNCTION: STARFLEETOP 0x0054eaa2
void nStoredProcedureArguments::tRequestBaseTransitionVictoryPointAdjustment::StreamOut( nDataStore::tOutput& output ) const
{
	output << field_0c << field_20 << field_24 << field_28;
}

// FUNCTION: STARFLEETOP 0x0054ead2
void nStoredProcedureArguments::tRequestBaseTransitionVictoryPointAdjustment::StreamIn( nDataStore::tInput& input )
{
	input >> field_0c >> field_20 >> field_24 >> field_28;
}
