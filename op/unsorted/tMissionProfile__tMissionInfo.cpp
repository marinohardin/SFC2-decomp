#include "unsorted/tMissionProfile.h"
#include "Common/DataStore/DataStoreOutput.h"

// FUNCTION: STARFLEETOP 0x0053d60f
void tMissionProfile::tMissionInfo::fn_0053d60f( const fn_0053d60f_arg& source )
{
	field_0c = &source;
	field_20 = source.field_14;
	field_30 = source.field_00;
}

// FUNCTION: STARFLEETOP 0x0053d638
void tMissionProfile::tMissionInfo::StreamOut( nDataStore::tOutput& output ) const
{
	output << field_20 << (int32u)field_30<< field_10;
}
