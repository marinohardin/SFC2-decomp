// Unit:      unsorted/tTaskDetermineMissionList.cpp
// Functions: 0x0057fac3 to 0x0057fb11, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Meta/Servers/Mission/AsynchMissionProcedures/TaskDetermineMissionList.h"

// FUNCTION: STARFLEETOP 0x0057fac3
tTaskDetermineMissionList::tTaskDetermineMissionList( void* param_1, tMissionMatcherCtlrS* param_2, void* param_3 )
	: field_04( param_1 ),
	  field_08( param_2 ),
	  field_0c( param_3 )
{
}

// FUNCTION: STARFLEETOP 0x0057faf5
// FUNCTION: STARFLEETOP 0x0057fb11
tTaskDetermineMissionList::~tTaskDetermineMissionList()
{
}
