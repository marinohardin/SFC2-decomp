//	ChooseMissionRequest.cpp
//
//	The request that chooses a mission, its mission selections and its response.
//
#define DATASTORE_OUT_OF_LINE_BUFFER_GET	// MATCH-ONLY: tBuffer::Get is the copy in fn_0042A000.cpp (0x0042a31c)
#define DATASTORE_OUT_OF_LINE_BUFFER_READ	// MATCH-ONLY: tBuffer::Read is the copy in fn_00428313.cpp (0x00428313)
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/DataStore/Streamable.h"
#include "Common/DateAndTime.h"
#include "Common/Exceptions/Validate.h"
#include "Meta/MetaDatabase/StoredProcedures/MissionProcedures/ChooseMissionRequest.h"
#include "unsorted/tStoresState.h"
#include "unsorted/nSwitch__tAddress.h"

namespace nDataStore
{
// The vector operator emitted at 0x005500fa (unsorted/fn_00550000.cpp).
tOutput& operator<<( tOutput& output, const std::vector<tStoresState::tFighterInfo>& value );
// The vector operator>> emitted at 0x00550150 (unsorted/fn_00550000.cpp).
template<> tInput& operator>>( tInput& input, std::vector< nStoredProcedureArguments::tChooseMissionRequest::tMissionSelection >& value );
}

#include <stdlib.h>

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose empty destructor is folded to 0x004bd431; nothing names it.
// FUNCTION: STARFLEETOP 0x0054fbcd
void fn_0054fbcd() { atexit( fn_004bd431 ); }

namespace nStoredProcedureArguments
{

// FUNCTION: STARFLEETOP 0x0054fbd9
tChooseMissionRequest::tMissionSelection::tMissionSelection()
	: field_0c( "" ), field_1c( false )
{
}

// The destructor is the implicit one: it stores no vftable.
// FUNCTION: STARFLEETOP 0x0054fc38 ??_GtMissionSelection@tChooseMissionRequest@nStoredProcedureArguments@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x0054fc54 ??1tMissionSelection@tChooseMissionRequest@nStoredProcedureArguments@@UAE@XZ

// FUNCTION: STARFLEETOP 0x0054fc8b
tChooseMissionRequest::tMissionSelection::tMissionSelection( const std::string& name, bool flag )
	: field_0c( name ), field_1c( flag )
{
}

// FUNCTION: STARFLEETOP 0x0054fceb
void tChooseMissionRequest::tMissionSelection::StreamOut( nDataStore::tOutput& output ) const
{
	output << field_0c << field_1c;
}

// FUNCTION: STARFLEETOP 0x0054fd15
void tChooseMissionRequest::tMissionSelection::StreamIn( nDataStore::tInput& input )
{
	input >> field_0c >> field_1c;
}

// The constructor's definition is what makes this unit emit the class's vtable and implicit
// destructor.
// HYPOTHESIS: tResponse's argument type is not known.
// FUNCTION: STARFLEETOP 0x0054fd38
tChooseMissionRequest::tChooseMissionResponse::tChooseMissionResponse( const tChooseMissionRequest* pRequest )
	: nSwitch::tResponse( (int32) pRequest ),
	  field_10( -1 ),
	  field_24( true )
{
}

// FUNCTION: STARFLEETOP 0x0054fd7c ??_GtChooseMissionResponse@tChooseMissionRequest@nStoredProcedureArguments@@UAEPAXI@Z

// The implicit destructor: the original's stores no vtable, so the class declares none.
// FUNCTION: STARFLEETOP 0x0054fd98 ??1tChooseMissionResponse@tChooseMissionRequest@nStoredProcedureArguments@@UAE@XZ

// HYPOTHESIS: the parameters' names and meanings; the last is the request answered, as above.
// FUNCTION: STARFLEETOP 0x0054fdcd
tChooseMissionRequest::tChooseMissionResponse::tChooseMissionResponse( int32u param_1, nDatabase::tID id, bool flag, const tChooseMissionRequest* pRequest )
	: nSwitch::tResponse( (int32) pRequest ),
	  field_10( param_1 ),
	  field_14( id ),
	  field_24( flag )
{
}

// HYPOTHESIS: the first call is the base's stream function, which the exe holds as
// tDateAndTime::StreamOut (identical code), as for the other responses.
// FUNCTION: STARFLEETOP 0x0054fe2e
void tChooseMissionRequest::tChooseMissionResponse::StreamOut( nDataStore::tOutput& output ) const
{
	static_cast<const tDateAndTime*>( static_cast<const nDataStore::tStreamable*>( this ) )->tDateAndTime::StreamOut( output );

	output << field_10 << field_14 << field_24;
}

// FUNCTION: STARFLEETOP 0x0054fe6f
void tChooseMissionRequest::tChooseMissionResponse::StreamIn( nDataStore::tInput& input )
{
	tResponse::StreamIn( input );

	field_24 = ( input >> field_10 >> field_14 ).Get() != 0;
}

// FUNCTION: STARFLEETOP 0x0054fea7
tChooseMissionRequest::tChooseMissionRequest()
	: fValue( 45000 ), fFlag( false )
{
	fObjectVersion = 2;
}

// FUNCTION: STARFLEETOP 0x0054fedb ??_GtChooseMissionRequest@nStoredProcedureArguments@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x0054fef7 ??1tChooseMissionRequest@nStoredProcedureArguments@@UAE@XZ

// FUNCTION: STARFLEETOP 0x0054ff2c
tChooseMissionRequest::tChooseMissionRequest( tSmartPtr<nSwitch::tAddress> address, int32 param_2, const std::vector<tMissionSelection>& selections, int32u value, bool flag )
	: tRequestWithResponse( address, param_2 ), fSelections( selections ), fValue( value ), fFlag( flag )
{
	fObjectVersion = 2;
}

// FUNCTION: STARFLEETOP 0x0054ffa3
void tChooseMissionRequest::StreamOut( nDataStore::tOutput& output ) const
{
	tRequestWithResponse::StreamOut( output );
	// MATCH-ONLY: the original calls the identical code of another vector's operator, so the
	// selections are viewed as that type.
	output << *(const std::vector<tStoresState::tFighterInfo>*)&fSelections << fValue << fFlag;
}

// FUNCTION: STARFLEETOP 0x0054ffe5
void tChooseMissionRequest::vfunction3( nDataStore::tInput& input )
{
	tRequestWithResponse::vfunction3( input );
	int8u c = fObjectVersion;
	fObjectVersion = 2;
	switch( c )
	{
	case 0:
		input >> fSelections;
		fValue = 45000;
		break;
	case 1:
		input >> fSelections >> fValue;
		break;
	case 2:
		fFlag = ( input >> fSelections >> fValue ).Get() != 0;
		break;
	default:
#line 195
		validate( 0 );
	}
}

// FUNCTION: STARFLEETOP 0x0055021b
tChooseMissionRequest::tMissionSelection::tMissionSelection( const tMissionSelection& other )
	: nDataStore::tStreamable( other ), field_0c( other.field_0c ), field_1c( other.field_1c )
{
}

}
