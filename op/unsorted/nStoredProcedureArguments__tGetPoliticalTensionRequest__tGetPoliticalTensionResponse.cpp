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
#include "unsorted/tPoliticalTensionMatrix.h"

#include "unsorted/nStoredProcedureArguments__tGetPoliticalTensionRequest.h"







class tCurrentTime;
// HYPOTHESIS: the request's accessors of its members at +0x18 and +0x1c, which the linker shares
// with these two (claimed in fn_005C7EAC.cpp).
long __fastcall fn_005c7fb3(char* param_1);
long __fastcall fn_005c7fb7(tCurrentTime* param_1);

namespace nStoredProcedureArguments { class tGetPoliticalTensionRequest::tGetPoliticalTensionResponse : public nSwitch::tResponse
	{
	public:
		tGetPoliticalTensionResponse();
		// HYPOTHESIS: the parameter types; the bytes show two objects passed by address.
		tGetPoliticalTensionResponse( const tGetPoliticalTensionRequest& request, tPoliticalTensionMatrix& matrix );
		virtual ~tGetPoliticalTensionResponse();
		virtual void StreamOut( nDataStore::tOutput& output ) const;
		virtual void StreamIn( nDataStore::tInput& input );

		std::string field_10;
	};
}

// FUNCTION: STARFLEETOP 0x0054b855
nStoredProcedureArguments::tGetPoliticalTensionRequest::tGetPoliticalTensionResponse::tGetPoliticalTensionResponse()
	: tResponse( 0 ),
	field_10( "???" )
{
}

// FUNCTION: STARFLEETOP 0x0054b8cc
nStoredProcedureArguments::tGetPoliticalTensionRequest::tGetPoliticalTensionResponse::tGetPoliticalTensionResponse( const tGetPoliticalTensionRequest& request, tPoliticalTensionMatrix& matrix )
	: tResponse( 0 ),
	field_10( "???" )
{
	tPoliticalTensionMatrix::tPoliticalTensionVector::tPoliticalTension tension;
	if( matrix.fn_0053b478( fn_005c7fb3( (char*) &request ), fn_005c7fb7( (tCurrentTime*) &request ), tension ) )
		field_10 = matrix.fn_0053ba92( tension, true );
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
