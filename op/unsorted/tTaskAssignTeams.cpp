// Unit:      unsorted/tTaskAssignTeams.cpp
// Functions: 0x0057ea11 to 0x0057ea54, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tTaskAssignTeams.h"
#include "unsorted/fn_004bd431_Object.h"

// HYPOTHESIS: a global object that nothing else refers to; its name is not known.
// FUNCTION: STARFLEETOP 0x0057ea05 _$E17
fn_004bd431_Object g_0057ea05_object;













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
