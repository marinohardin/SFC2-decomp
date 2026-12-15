#include "unsorted/nStoredProcedureArguments__tRequestEmpireStatus__tRequestEmpireStatusResponse.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DateAndTime.h"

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

// HYPOTHESIS: the original calls nSwitch::tAssignSwitchID::vfunction3 (0x00716280) here, not
// tDateAndTime::StreamIn; that class has no header yet (HEADER REQUEST), so the relocation differs.
// FUNCTION: STARFLEETOP 0x0055524e
void nStoredProcedureArguments::tRequestEmpireStatus::tRequestEmpireStatusResponse::StreamIn( nDataStore::tInput& input )
{
	static_cast<tDateAndTime*>( static_cast<nDataStore::tStreamable*>( this ) )->tDateAndTime::StreamIn( input );
	input >> field_10;
}
