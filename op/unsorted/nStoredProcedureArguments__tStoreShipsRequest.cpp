#include "unsorted/nStoredProcedureArguments__tStoreShipsRequest.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "unsorted/tSupplyDockInfo.h"
#include "unsorted/tTeamMissionCompleteResults.h"
#include "unsorted/nSwitch__tAddress.h"

namespace nStoredProcedureArguments
{

// FUNCTION: STARFLEETOP 0x0055a9f2
tStoreShipsRequest::tStoreShipsRequest()
{
}

// The destructor is the implicit one, compiled with the vftable from the constructor above.
// FUNCTION: STARFLEETOP 0x0055aa3e ??_GtStoreShipsRequest@nStoredProcedureArguments@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x0055aa5a ??1tStoreShipsRequest@nStoredProcedureArguments@@UAE@XZ

// FUNCTION: STARFLEETOP 0x0055aa9e
tStoreShipsRequest::tStoreShipsRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, std::vector<tShip> param_3, nDatabase::tID param_4 )
	: nSwitch::tRequestWithResponse( replyAddress, param_2 ),
	  field_18( param_3 ),
	  field_28( param_4 )
{
}

// FUNCTION: STARFLEETOP 0x0055ab3a
void tStoreShipsRequest::StreamOut( nDataStore::tOutput& output ) const
{
	tRequestWithResponse::StreamOut( output );
	// HYPOTHESIS: 0x0053e8db is declared on the input stream; its real types are not known.
	*(nDataStore::tOutput*)&fn_0053e8db( *(nDataStore::tInput*)&output, (void*)&field_18 ) << field_28;
}

// FUNCTION: STARFLEETOP 0x0055ab65
void tStoreShipsRequest::StreamIn( nDataStore::tInput& input )
{
	tRequestWithResponse::vfunction3( input );
	nDataStore::operator>>( input, field_18 ) >> field_28;
}

}
