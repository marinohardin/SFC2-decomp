#define DATASTORE_OUT_OF_LINE_READ_STRING	// MATCH-ONLY: the original calls the out-of-line operator>>( std::string& ) (0x0042a397)
#define DATASTORE_OUT_OF_LINE_WRITE	// MATCH-ONLY: the original calls the out-of-line operator<<( const std::string& ) (0x0042a116)
#include "unsorted/nStoredProcedureArguments__tMetaMapMoveRequest.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/DateAndTime.h"
#include <stdlib.h>

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose empty destructor is folded to 0x004bd431; nothing names it.
// FUNCTION: STARFLEETOP 0x0054dce4
void fn_0054dce4() { atexit( fn_004bd431 ); }

namespace nStoredProcedureArguments
{

// FUNCTION: STARFLEETOP 0x0054dcf0
tMetaMapMoveRequest::tMetaMapMoveResponse::tMetaMapMoveResponse()
	: nSwitch::tResponse( 0 ),
	field_10( 0 ),
	field_34( 0 ),
	field_38( "" )
{
}

// The class's destructor is implicit; the constructors here emit the vftable.
// FUNCTION: STARFLEETOP 0x0054dd67 ??_GtMetaMapMoveResponse@tMetaMapMoveRequest@nStoredProcedureArguments@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x0054dd83 ??1tMetaMapMoveResponse@tMetaMapMoveRequest@nStoredProcedureArguments@@UAE@XZ

// FUNCTION: STARFLEETOP 0x0054ddd5
tMetaMapMoveRequest::tMetaMapMoveResponse::tMetaMapMoveResponse( const nDatabase::tID& param_1, const tHexPoint& param_2, int32 param_3, const std::string& param_4 )
	: nSwitch::tResponse( 0 ),
	field_10( param_1 ),
	field_20( param_2 ),
	field_34( param_3 ),
	field_38( param_4 )
{
}

// FUNCTION: STARFLEETOP 0x0054de6b
void tMetaMapMoveRequest::tMetaMapMoveResponse::StreamOut( nDataStore::tOutput& output ) const
{
	// MATCH-ONLY: the call goes to tDateAndTime::StreamOut, the body the linker shares with
	// nSwitch::tResponse::StreamOut.
	static_cast<const tDateAndTime*>( static_cast<const nDataStore::tStreamable*>( this ) )->tDateAndTime::StreamOut( output );
	// HYPOTHESIS: field_34 is written through the unsigned overload (0x00535919).
	output << field_10 << field_20 << (int32u) field_34 << field_38;
}

// FUNCTION: STARFLEETOP 0x0054deab
void tMetaMapMoveRequest::tMetaMapMoveResponse::StreamIn( nDataStore::tInput& input )
{
	tResponse::StreamIn( input );
	input >> field_10 >> field_20 >> field_34 >> field_38;
}

}
