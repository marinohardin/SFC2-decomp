// Unit:      unsorted/tTaskAssignTeams.cpp
// Functions: 0x0057ea11 to 0x0057ea54, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/BaseTypes.h"

// HYPOTHESIS: the base is not recovered; the members are the constructor's four stores, their
// types and meanings unknown.
class tTaskAssignTeams
{
public:
	tTaskAssignTeams( int32 param_1, int32 param_2, int32 param_3, int32 param_4 );
	virtual ~tTaskAssignTeams();

	int32 field_04;
	int32 field_08;
	int32 field_0c;
	int32 field_10;
};

// FUNCTION: STARFLEETOP 0x0057ea11
tTaskAssignTeams::tTaskAssignTeams( int32 param_1, int32 param_2, int32 param_3, int32 param_4 )
	: field_04( param_1 ), field_08( param_2 ), field_0c( param_3 ), field_10( param_4 )
{
}

// FUNCTION: STARFLEETOP 0x0057ea38
// FUNCTION: STARFLEETOP 0x0057ea54
tTaskAssignTeams::~tTaskAssignTeams()
{
}
