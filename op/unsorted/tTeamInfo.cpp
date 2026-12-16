//
//	tTeamInfo.cpp
//
//	tTeamInfo, declared in tMissionProfile.h.
//
#include "unsorted/tMissionProfile.h"
#include "Common/DataStore/DataStoreOutput.h"

// FUNCTION: STARFLEETOP 0x00540bff
tTeamInfo::tTeamInfo()
{
	field_0c = false;
	field_10 = 0.0f;
	field_14 = 0;
	field_18 = 0;
}

// FUNCTION: STARFLEETOP 0x00540cc1
void tTeamInfo::StreamOut( nDataStore::tOutput& output ) const
{
	output << field_0c << field_10 << field_14 << field_18 << field_1c << field_60 << field_50 << field_40;
}
