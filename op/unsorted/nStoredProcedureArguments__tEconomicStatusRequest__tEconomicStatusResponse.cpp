//	nStoredProcedureArguments__tEconomicStatusRequest__tEconomicStatusResponse.cpp
//
#include "unsorted/nStoredProcedureArguments__tEconomicStatusRequest.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DateAndTime.h"
#include <stdlib.h>

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose empty destructor is folded to 0x004bd431;
// no code names the object or its class.
// FUNCTION: STARFLEETOP 0x0054b402
void fn_0054b402()
{
	atexit( fn_004bd431 );
}

namespace nStoredProcedureArguments
{

// FUNCTION: STARFLEETOP 0x0054b40e
tEconomicStatusRequest::tEconomicStatusResponse::tEconomicStatusResponse()
	: nSwitch::tResponse( 0 )
{
	field_3c = 0;
	field_40 = 0;
}

// FUNCTION: STARFLEETOP 0x0054b44f ??_GtEconomicStatusResponse@tEconomicStatusRequest@nStoredProcedureArguments@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x0054b46b ??1tEconomicStatusResponse@tEconomicStatusRequest@nStoredProcedureArguments@@UAE@XZ

// FUNCTION: STARFLEETOP 0x0054b4a0
tEconomicStatusRequest::tEconomicStatusResponse::tEconomicStatusResponse( const tEmpireEconomicStatus& status, int32u param_2, int32u param_3 )
	: nSwitch::tResponse( 0 ),
	  field_10( status ),
	  field_3c( param_2 ),
	  field_40( param_3 )
{
}

// FUNCTION: STARFLEETOP 0x0054b4ea
void tEconomicStatusRequest::tEconomicStatusResponse::StreamOut( nDataStore::tOutput& output ) const
{
	// MATCH-ONLY: the call goes to tDateAndTime::StreamOut. HYPOTHESIS: nSwitch::tResponse derives
	// from tDateAndTime (its m_0c is fTime); its header does not say so yet, hence the cast.
	static_cast<const tDateAndTime*>( static_cast<const nDataStore::tStreamable*>( this ) )->tDateAndTime::StreamOut( output );

	output << field_10 << field_3c << field_40;
}

// FUNCTION: STARFLEETOP 0x0054b51d
void tEconomicStatusRequest::tEconomicStatusResponse::StreamIn( nDataStore::tInput& input )
{
	tResponse::StreamIn( input );
	// HYPOTHESIS: written through operator<<( int32u ) but read back through operator>>( long& ).
	input >> field_10 >> reinterpret_cast<long&>( field_3c ) >> reinterpret_cast<long&>( field_40 );
}

};
