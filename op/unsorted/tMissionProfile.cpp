// Unit: unsorted/tMissionProfile.cpp
#include "Common/DataStore/DataStoreOutput.h"
#include "unsorted/tMissionProfile.h"
#include "unsorted/tPreparedMissions.h"

// FUNCTION: STARFLEETOP 0x0053d35e
tMissionProfile::tMissionProfile()
	: field_50( 0x04000000 ), field_6c( 0 ), field_70( -1 )
{
}

// The class declares no destructor: the exe's one stores no vtable pointer, so it is the
// compiler's own and is claimed by symbol.

// FUNCTION: STARFLEETOP 0x0053d423 ??1tMissionProfile@@UAE@XZ

// FUNCTION: STARFLEETOP 0x0053d473
void tMissionProfile::StreamOut( nDataStore::tOutput& output ) const
{
	// HYPOTHESIS: field_54 has the layout of fn_0042b0fd_owner, the type 0x0053d6fe takes.
	fn_0053d6fe( output << field_0c << field_40 << field_50, (const fn_0042b0fd_owner&)field_54 )
		<< field_64 << field_68 << field_6c << field_70;
}
