//	nStoredProcedureArguments__tEconomicStatusRequest__tEconomicStatusResponse.cpp
//
#include "unsorted/nStoredProcedureArguments__tEconomicStatusRequest.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/DateAndTime.h"

namespace nStoredProcedureArguments
{

// FUNCTION: STARFLEETOP 0x0054b4ea
void tEconomicStatusRequest::tEconomicStatusResponse::StreamOut( nDataStore::tOutput& output ) const
{
	// MATCH-ONLY: the call goes to tDateAndTime::StreamOut. HYPOTHESIS: nSwitch::tResponse derives
	// from tDateAndTime (its m_0c is fTime); its header does not say so yet, hence the cast.
	static_cast<const tDateAndTime*>( static_cast<const nDataStore::tStreamable*>( this ) )->tDateAndTime::StreamOut( output );

	output << field_10 << field_3c << field_40;
}

};
