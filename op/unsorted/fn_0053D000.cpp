// Unit:      unsorted/fn_0053D000.cpp
// Functions: 0x0053d1bd to 0x0053d1bd, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <memory>
#include "unsorted/tMissionCompleteResults.h"
#include "unsorted/tTeamMissionCompleteResults.h"

// HYPOTHESIS: tObject_0053d20b is tTeamMissionCompleteResults, whose copy constructor this calls.
namespace std {
// FUNCTION: STARFLEETOP 0x0053d1bd
template<> void _Construct( tObject_0053d20b* _P, const tObject_0053d20b& _V )
{
	new ( (void*)_P ) tTeamMissionCompleteResults( *(const tTeamMissionCompleteResults*)&_V );
}
}
