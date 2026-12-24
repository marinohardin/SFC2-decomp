// Unit:      unsorted/nStoredProcedureArguments__tRequestPostMissionTeamUpdate.cpp
// Functions: 0x0055e63c to 0x0055e811, 6 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nStoredProcedureArguments__tRequestPostMissionTeamUpdate.h"

// MATCH-ONLY: the vector's copy constructor is the library's, written out in the unit that holds
// its copy (0x00427bb2); declared here so that it is called, not inlined.
template<>
std::vector< tShip >::vector( const std::vector< tShip >& _X );

// HYPOTHESIS: only the place of field_28's store differs: the original stores it before the
// vector's argument is pushed, this just before the call. The build is exact when field_18 and
// field_28 are one member, a struct of a tID and a bool with an inline constructor from the two;
// the class keeps them apart because the copy constructor (0x0059f653) initializes each by name.
// FUNCTION: STARFLEETOP 0x0055e63c
nStoredProcedureArguments::tRequestPostMissionTeamUpdate::tRequestPostMissionTeamUpdate( const nDatabase::tID& param_1, bool param_2, const std::vector<tShip>& param_3, const tCompressedPosition& param_4, int32 param_5 )
	: field_18( param_1 ), field_28( param_2 ), field_2c( param_3 ), field_3c( param_4 ), field_50( param_5 )
{
}

// FUNCTION: STARFLEETOP 0x0055e6d3
// FUNCTION: STARFLEETOP 0x0055e750
nStoredProcedureArguments::tRequestPostMissionTeamUpdate::~tRequestPostMissionTeamUpdate()
{
}
