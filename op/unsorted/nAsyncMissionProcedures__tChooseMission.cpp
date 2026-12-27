// Unit:      unsorted/nAsyncMissionProcedures__tChooseMission.cpp
// Functions: 0x00577689 to 0x005776a5, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Timer/HeartbeatTimer.h"
#include "unsorted/nAsyncMissionProcedures__tChooseMission.h"

// Defined in unsorted/fn_0053D691.cpp.
template<> std::vector< nDatabase::tID >::~vector();

// FUNCTION: STARFLEETOP 0x00577689
// FUNCTION: STARFLEETOP 0x005776a5
nAsyncMissionProcedures::tChooseMission::~tChooseMission()
{
	if( field_1fc != -1 && field_1f8.Get() != NULL && field_1f8.Get()->fn_00717a90() )
	{
		field_1f8.Get()->fn_00717d90( field_1fc );
	}

	if( field_1f4 != NULL )
	{
		delete field_1f4;
		field_1f4 = NULL;
	}
	if( field_574 != NULL )
	{
		delete field_574;
		field_574 = NULL;
	}
	if( field_570 != NULL )
	{
		delete field_570;
		field_570 = NULL;
	}
	if( field_57c != NULL )
	{
		delete field_57c;
		field_57c = NULL;
	}
	if( field_578 != NULL )
	{
		delete field_578;
		field_578 = NULL;
	}
}
