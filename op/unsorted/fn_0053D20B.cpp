// Unit:      unsorted/fn_0053D20B.cpp
// Functions: 0x0053d20b to 0x0053d342, 3 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include <string>
#include <vector>

#include "Common/BaseTypes.h"
#include "Common/DataStore/Streamable.h"
#include "Common/Database/DatabaseID.h"
#include "unsorted/tShip.h"

// MATCH-ONLY: the vector's copy constructor is the library's, written out in the unit that holds
// its copy (0x00427bb2); declared here so that it is called, not inlined.
template<>
std::vector< tShip >::vector( const std::vector< tShip >& _X );

#include "unsorted/tTeamMissionCompleteResults.h"
// The class is in unsorted/tTeamMissionCompleteResults.h; empty lines keep the line numbers.






















// HYPOTHESIS: the compiler's implicit memberwise copy constructor, written out.
// FUNCTION: STARFLEETOP 0x0053d27e
tTeamMissionCompleteResults::tTeamMissionCompleteResults( const tTeamMissionCompleteResults& source )
	: nDataStore::tStreamable( source ),
	  field_0xc( source.field_0xc ),
	  field_0x10( source.field_0x10 ),
	  field_0x20( source.field_0x20 ),
	  field_0x30( source.field_0x30 ),
	  field_0x34( source.field_0x34 ),
	  field_0x38( source.field_0x38 ),
	  field_0x3c( source.field_0x3c ),
	  field_0x4c( source.field_0x4c ),
	  field_0x50( source.field_0x50 ),
	  field_0x54( source.field_0x54 )
{
}
