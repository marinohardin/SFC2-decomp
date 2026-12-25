#define DATASTORE_OUT_OF_LINE_BUFFER_GET	// MATCH-ONLY: tBuffer::Get is the out-of-line copy in fn_0042A000.cpp (0x0042a31c)
#define DATASTORE_OUT_OF_LINE_BUFFER_READ	// MATCH-ONLY: no unit defines tBuffer::Read (0x00428313) yet; a consumer keeps the original code until one does
#define DATASTORE_OUT_OF_LINE_READ_STRING	// MATCH-ONLY: the original calls the out-of-line operator>>( std::string& ) (0x0042a397)
#define DATASTORE_OUT_OF_LINE_GET	// MATCH-ONLY: the original calls the out-of-line copy of tInput::Get (0x0042a309)
#include "unsorted/tMissionProfile.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/DataStore/DataStoreInput.h"
namespace std { template<> void _Construct( tTeamInfo* _P, const tTeamInfo& _V ); }	// unsorted/fn_0053D691.cpp
template<> void std::vector< tTeamInfo >::reserve( size_type _N ); namespace nDataStore { template<> tOutput& operator<<( tOutput& output, const std::vector< tTeamInfo >& value ); }	// fn_0053D691.cpp
// FUNCTION: STARFLEETOP 0x0053d530
tMissionProfile::tMissionInfo::tMissionInfo() :
	field_0c( 0 ),
	field_30( -0.1f )
{
}

// FUNCTION: STARFLEETOP 0x0053d58f ??_GtMissionInfo@tMissionProfile@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x0053d5ab
tMissionProfile::tMissionInfo::tMissionInfo( const fn_0053d60f_arg& source )
{
	fn_0053d60f( source );
}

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
	output << field_20 << field_30 << field_10;
}

// FUNCTION: STARFLEETOP 0x0053d662
void tMissionProfile::tMissionInfo::StreamIn( nDataStore::tInput& input )
{
	input >> field_20 >> field_30 >> field_10;
	field_0c = 0;
}

// FUNCTION: STARFLEETOP 0x0054022d
tMissionProfile::tMissionInfo::tMissionInfo( const tMissionInfo& source )
	: nDataStore::tStreamable( source ),
	  field_0c( source.field_0c ),
	  field_10( source.field_10 ),
	  field_20( source.field_20 ),
	  field_30( source.field_30 )
{
}
