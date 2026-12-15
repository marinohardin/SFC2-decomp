#include "Meta/Servers/Mission/AsynchMissionProcedures/tTaskPrepareMatchedMission.h"

// FUNCTION: STARFLEETOP 0x00581a65
tTaskPrepareMatchedMission::tTaskPrepareMatchedMission( int32 param_1, int32 param_2, int32 param_3, int32 param_4 )
	: field_04( param_3 ), field_08( param_1 ), field_0c( param_2 ), field_10( param_4 )
{
}

// FUNCTION: STARFLEETOP 0x00581a8c
// MATCH-ONLY: the original's destructor is 7 bytes (vtable store, ret); the body is empty
// because the four int32 members need no destruction. Both addresses verify exact.
// FUNCTION: STARFLEETOP 0x00581aa8
tTaskPrepareMatchedMission::~tTaskPrepareMatchedMission()
{
}
