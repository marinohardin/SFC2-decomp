#include "Meta/Servers/Mission/AsynchMissionProcedures/tTaskPrepareMatchedMission.h"
#include "unsorted/fn_004bd431_Object.h"

// HYPOTHESIS: a global object that nothing else refers to; its name is not known.
// FUNCTION: STARFLEETOP 0x00581a59 _$E16
fn_004bd431_Object g_00581a59_object;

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
