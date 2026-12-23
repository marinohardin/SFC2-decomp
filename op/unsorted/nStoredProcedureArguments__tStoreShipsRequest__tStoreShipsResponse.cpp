// Unit:      unsorted/nStoredProcedureArguments__tStoreShipsRequest__tStoreShipsResponse.cpp
// Functions: 0x0055a87d to 0x0055a9c7, 6 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nStoredProcedureArguments__tStoreShipsRequest.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/DateAndTime.h"
#include "unsorted/nSwitch__tResponse.h"
#include "unsorted/tSupplyDockInfo.h"
#include "unsorted/tTeamMissionCompleteResults.h"

// HYPOTHESIS: only the offsets of the two members are known, from the stream functions.
namespace nStoredProcedureArguments { class tStoreShipsRequest::tStoreShipsResponse : public nSwitch::tResponse
	{
	public:
		void fn_0055a99c( nDataStore::tOutput& output ) const;
		void fn_0055a9c7( nDataStore::tInput& input );

		char field_10[0x10];
		nDatabase::tID field_20;
	};
}

using namespace nStoredProcedureArguments;

// FUNCTION: STARFLEETOP 0x0055a99c
void nStoredProcedureArguments::tStoreShipsRequest::tStoreShipsResponse::fn_0055a99c( nDataStore::tOutput& output ) const
{
	// MATCH-ONLY: the call goes to tDateAndTime::StreamOut, as in 0x00557a4e.
	static_cast<const tDateAndTime*>( static_cast<const nDataStore::tStreamable*>( this ) )->tDateAndTime::StreamOut( output );

	// HYPOTHESIS: 0x0053e8db is declared on the input stream; its real types are not known.
	*(nDataStore::tOutput*)&fn_0053e8db( *(nDataStore::tInput*)&output, (void*)field_10 ) << field_20;
}

// FUNCTION: STARFLEETOP 0x0055a9c7
void nStoredProcedureArguments::tStoreShipsRequest::tStoreShipsResponse::fn_0055a9c7( nDataStore::tInput& input )
{
	tResponse::StreamIn( input );
	nDataStore::operator>>( input, *(std::vector<tShip>*)field_10 ) >> field_20;
}
