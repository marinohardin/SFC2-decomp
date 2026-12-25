// Unit: unsorted/tMissionProfile.cpp
// MATCH-ONLY: tInput::Read stays out of line (0x0042a377), so the vector operator emitted here
// does not bring an inline tBuffer::Read with this tree's path into the unit.
#define DATASTORE_OUT_OF_LINE_READ
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "unsorted/tMissionProfile.h"
#include "unsorted/tPreparedMissions.h"

// FUNCTION: STARFLEETOP 0x0053d35e
tMissionProfile::tMissionProfile()
	: field_50( 0x04000000 ), field_6c( 0 ), field_70( -1 )
{
}

// FUNCTION: STARFLEETOP 0x0053d3c3 ??_GtMissionProfile@@UAEPAXI@Z

// tMissionInfo declares no destructor either: this is the compiler's own.
// FUNCTION: STARFLEETOP 0x0053d3df ??1tMissionInfo@tMissionProfile@@UAE@XZ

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

// FUNCTION: STARFLEETOP 0x0053d4cf
void tMissionProfile::StreamIn( nDataStore::tInput& input )
{
	// HYPOTHESIS: the call at 0x0053d754 reads a vector of tMissionInfo into field_54, while the
	// destructor's callee is known as the vector of tID; one of the two element types is wrong.
	// The integers are read through the long operator (0x00535998).
	input >> field_0c >> field_40 >> (int32s&)field_50
		>> (std::vector< tMissionInfo >&)field_54
		>> (int32s&)field_64 >> (int32s&)field_68 >> (int32s&)field_6c >> (int32s&)field_70;
}

// FUNCTION: STARFLEETOP 0x0054014a
tMissionProfile::tMissionProfile( const tMissionProfile& source )
	: nDataStore::tStreamable( source ), field_0c( source.field_0c ), field_40( source.field_40 ),
	  field_50( source.field_50 ), field_54( source.field_54 ), field_64( source.field_64 ),
	  field_68( source.field_68 ), field_6c( source.field_6c ), field_70( source.field_70 )
{
}
