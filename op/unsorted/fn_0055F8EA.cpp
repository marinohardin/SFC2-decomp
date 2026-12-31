#define DATASTORE_OUT_OF_LINE_WRITE	// MATCH-ONLY: the string write is the out-of-line copy in tClientCharacter.cpp (0x0042a116)
#define DATASTORE_OUT_OF_LINE_READ_INT32U	// MATCH-ONLY: the original calls 0x00535998
#define DATASTORE_OUT_OF_LINE_READ_STRING	// MATCH-ONLY: the original calls 0x0042a397
#include "unsorted/nStoredProcedureArguments__tVerifyClientRequest.h"
#include "Common/DataStore/DataStoreInput.h"
// The class is in unsorted/nStoredProcedureArguments__tVerifyClientRequest.h; empty lines keep the line numbers.



















#include <stdlib.h>

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose empty destructor is folded to 0x004bd431; nothing names it.
// FUNCTION: STARFLEETOP 0x0055f8de
void fn_0055f8de() { atexit( fn_004bd431 ); }

namespace nStoredProcedureArguments
{

// FUNCTION: STARFLEETOP 0x0055f8ea
void tVerifyClientRequest::tVerifyClientRequestResponse::vfunction2( nDataStore::tOutput& output ) const
{
	( (const tDateAndTime*)this )->tDateAndTime::StreamOut( output );	// MATCH-ONLY: the linker shares this body with nSwitch::tResponse::StreamOut.
	output << m10 << m14;
}

// The read of the time is the body nSwitch::tResponse shares (0x00716280).
// MATCH-ONLY: the typedef names that class where the request's nested tResponse hides it.
typedef nSwitch::tResponse fn_00716280_reader;
// FUNCTION: STARFLEETOP 0x0055f911
void tVerifyClientRequest::tVerifyClientRequestResponse::vfunction3( nDataStore::tInput& input )
{
	((fn_00716280_reader*)this)->fn_00716280_reader::StreamIn( input );
	input >> m10 >> m14;
}

// FUNCTION: STARFLEETOP 0x0055f939
std::string tVerifyClientRequest::tVerifyClientRequestResponse::fn_0055f939() const
{
	return m14;
}

}
