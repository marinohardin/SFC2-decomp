// tMatchedMission (RTTI .?AVtMatchedMission@@; original file unknown).

// The exe calls the out-of-line copy of operator<<( const std::string& ) (0x0042a116).
#define DATASTORE_OUT_OF_LINE_WRITE

#include "unsorted/tMatchedMission.h"
#include "Common/DataStore/DataStoreOutput.h"

#include <vector>

// HYPOTHESIS: the element class of the vector at +0x9c; its name is not recovered.
class fn_0053cab7_elem;

namespace nDataStore
{

// 0x0053cab7
template<>
tOutput& operator<<( tOutput& output, const std::vector< fn_0053cab7_elem >& value );

}

// MATCH-ONLY: the header holds these members as bytes.
inline const nDataStore::tStreamable& AsStreamable( const int8u* field )
{
	return *reinterpret_cast< const nDataStore::tStreamable* >( field );
}

inline const std::string& AsString( const int8u* field )
{
	return *reinterpret_cast< const std::string* >( field );
}

// FUNCTION: STARFLEETOP 0x0053c8b4
void tMatchedMission::StreamOut( nDataStore::tOutput& output ) const
{
	output << AsStreamable( field_0c ) << AsString( field_1c ) << field_2c
		   << AsStreamable( field_30 ) << AsStreamable( field_60 ) << AsString( field_74 )
		   << AsString( field_fc ) << AsString( field_10c ) << AsString( field_11c )
		   << field_12c << field_ac << field_b0
		   << AsStreamable( field_b4 ) << AsStreamable( field_d4 )
		   << *reinterpret_cast< const std::vector< fn_0053cab7_elem >* >( field_9c )
		   << field_f8 << field_f4 << field_130
		   << AsStreamable( field_84 );
}
