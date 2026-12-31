#include "Common/DataStore/DataStoreOutput.h"
#include "Common/DateAndTime.h"
#include "unsorted/nStoredProcedureArguments__tCreateShipsRequest.h"
#include "unsorted/tPreparedMissions.h"
#include "unsorted/tMissionProfile.h"

#include "unsorted/fn_004bd431_Object.h"

// HYPOTHESIS: a global object that nothing else refers to; its name is not known.
// FUNCTION: STARFLEETOP 0x0055796c _$E26
fn_004bd431_Object g_0055796c_object;

namespace nStoredProcedureArguments
{

// FUNCTION: STARFLEETOP 0x00557a4e
void tCreateShipsRequest::tCreateShipsResponse::StreamOut( nDataStore::tOutput& output ) const
{
	// MATCH-ONLY: the call goes to tDateAndTime::StreamOut. HYPOTHESIS: nSwitch::tResponse derives
	// from tDateAndTime (its m_0c is fTime); its header does not say so yet, hence the cast.
	static_cast<const tDateAndTime*>( static_cast<const nDataStore::tStreamable*>( this ) )->tDateAndTime::StreamOut( output );

	// HYPOTHESIS: field_10 has the layout of fn_0042b0fd_owner, the type 0x0053d6fe takes.
	fn_0053d6fe( output, (const fn_0042b0fd_owner&)field_10 ) << field_20;
}

// FUNCTION: STARFLEETOP 0x00557a79
void tCreateShipsRequest::tCreateShipsResponse::StreamIn( nDataStore::tInput& input )
{
	tResponse::StreamIn( input );

	// MATCH-ONLY: 0x0053d754 is claimed for a vector of tMissionInfo, though it reads tIDs.
	nDataStore::operator>>( input, (std::vector<tMissionProfile::tMissionInfo>&)field_10 ) >> field_20;
}

};
