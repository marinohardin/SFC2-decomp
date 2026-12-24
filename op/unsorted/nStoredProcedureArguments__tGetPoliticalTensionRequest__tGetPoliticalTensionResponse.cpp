#define DATASTORE_OUT_OF_LINE_BUFFER_GET	// MATCH-ONLY: tBuffer::Get is the out-of-line copy in fn_0042A000.cpp (0x0042a31c)
#define DATASTORE_OUT_OF_LINE_BUFFER_READ	// MATCH-ONLY: tBuffer::Read is the out-of-line copy in fn_00428313.cpp (0x00428313)
// Unit:      unsorted/nStoredProcedureArguments__tGetPoliticalTensionRequest__tGetPoliticalTensionResponse.cpp
// Functions: 0x0054b855 to 0x0054b9f6, 6 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include <string>

#include "Common/DataStore/DataStoreOutput.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DateAndTime.h"
#include "unsorted/nSwitch__tResponse.h"

// HYPOTHESIS: only what the two stream functions need is declared.
namespace nStoredProcedureArguments { class tGetPoliticalTensionRequest
	{
	public:
		class tGetPoliticalTensionResponse;
	};
}

namespace nStoredProcedureArguments { class tGetPoliticalTensionRequest::tGetPoliticalTensionResponse : public nSwitch::tResponse
	{
	public:
		virtual ~tGetPoliticalTensionResponse();
		virtual void StreamOut( nDataStore::tOutput& output ) const;
		virtual void StreamIn( nDataStore::tInput& input );

		std::string field_10;
	};
}

// FUNCTION: STARFLEETOP 0x0054b8b0
// FUNCTION: STARFLEETOP 0x0054b99c
nStoredProcedureArguments::tGetPoliticalTensionRequest::tGetPoliticalTensionResponse::~tGetPoliticalTensionResponse()
{
}

// FUNCTION: STARFLEETOP 0x0054b9d9
void nStoredProcedureArguments::tGetPoliticalTensionRequest::tGetPoliticalTensionResponse::StreamOut( nDataStore::tOutput& output ) const
{
	// MATCH-ONLY: the linker shares tDateAndTime::StreamOut with nSwitch::tResponse::StreamOut.
	static_cast<const tDateAndTime*>( static_cast<const nDataStore::tStreamable*>( this ) )->tDateAndTime::StreamOut( output );
	output << field_10;
}

// FUNCTION: STARFLEETOP 0x0054b9f6
void nStoredProcedureArguments::tGetPoliticalTensionRequest::tGetPoliticalTensionResponse::StreamIn( nDataStore::tInput& input )
{
	tResponse::StreamIn( input );
	input >> field_10;
}
