#include "unsorted/nStoredProcedureArguments__tRequestEmpireStatus__tRequestEmpireStatusResponse.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DateAndTime.h"
#include "unsorted/nSwitch__tAddress.h"
#include <stdlib.h>

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose empty destructor is folded to 0x004bd431;
// nothing names the object or its class.
// FUNCTION: STARFLEETOP 0x0054ed90
void fn_0054ed90()
{
	atexit( fn_004bd431 );
}

// FUNCTION: STARFLEETOP 0x0054ed9c
nStoredProcedureArguments::tRequestEmpireStatus::tRequestEmpireStatusResponse::tRequestEmpireStatusResponse()
	: nSwitch::tResponse( 0 )
{
	field_10 = 0;
}

// FUNCTION: STARFLEETOP 0x0054edb4
// FUNCTION: STARFLEETOP 0x0054edd0
nStoredProcedureArguments::tRequestEmpireStatus::tRequestEmpireStatusResponse::~tRequestEmpireStatusResponse()
{
}

// FUNCTION: STARFLEETOP 0x0054ee10
nStoredProcedureArguments::tRequestEmpireStatus::tRequestEmpireStatus( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, long param_3 )
	: tRequestWithResponse( replyAddress, param_2 )
	, field_18( param_3 )
{
}

// FUNCTION: STARFLEETOP 0x0054edf4
// FUNCTION: STARFLEETOP 0x0054ee6a
nStoredProcedureArguments::tRequestEmpireStatus::~tRequestEmpireStatus()
{
}

// FUNCTION: STARFLEETOP 0x00555232
void nStoredProcedureArguments::tRequestEmpireStatus::tRequestEmpireStatusResponse::StreamOut( nDataStore::tOutput& output ) const
{
	// MATCH-ONLY: the call goes to tDateAndTime::StreamOut. HYPOTHESIS: nSwitch::tResponse derives
	// from tDateAndTime (its m_0c is fTime); its header does not say so yet, hence the cast.
	static_cast<const tDateAndTime*>( static_cast<const nDataStore::tStreamable*>( this ) )->tDateAndTime::StreamOut( output );

	// HYPOTHESIS: written through operator<<( int32u ) but read back through operator>>( long& ).
	output << (int32u)field_10;
}


// FUNCTION: STARFLEETOP 0x0055524e
void nStoredProcedureArguments::tRequestEmpireStatus::tRequestEmpireStatusResponse::StreamIn( nDataStore::tInput& input )
{

	tResponse::StreamIn( input );
	input >> field_10;
}
