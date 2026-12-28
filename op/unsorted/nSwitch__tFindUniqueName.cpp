// Unit:      unsorted/nSwitch__tFindUniqueName.cpp
// Functions: 0x0072ead0 to 0x0072ebf0, 5 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/nSwitch__tFindUniqueName.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"

// FUNCTION: STARFLEETOP 0x0072ead0
nSwitch::tFindUniqueName::tFindUniqueName()
{
}

// FUNCTION: STARFLEETOP 0x0072eb40
nSwitch::tFindUniqueName::tFindUniqueName( tSmartPtr<tAddress> replyAddress, int32 param_2 )
	: tRequestWithResponse( replyAddress, param_2 )
{
}

// FUNCTION: STARFLEETOP 0x0072ebd0
void nSwitch::tFindUniqueName::StreamOut( nDataStore::tOutput& output ) const
{
	tRequestWithResponse::StreamOut( output );
	output << field_18;
}

// FUNCTION: STARFLEETOP 0x0072ebf0
void nSwitch::tFindUniqueName::StreamIn( nDataStore::tInput& input )
{
	tRequestWithResponse::vfunction3( input );
	input >> field_18;
}
