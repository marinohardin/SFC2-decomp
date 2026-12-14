#define DATASTORE_OUT_OF_LINE_WRITE	// MATCH-ONLY: the string write is the out-of-line copy in tClientCharacter.cpp (0x0042a116)
#include "unsorted/nStoredProcedureArguments__tVerifyClientRequest.h"
// The class is in unsorted/nStoredProcedureArguments__tVerifyClientRequest.h; empty lines keep the line numbers.



















namespace nStoredProcedureArguments
{

// FUNCTION: STARFLEETOP 0x0055f8ea
void tVerifyClientRequest::tVerifyClientRequestResponse::vfunction2( nDataStore::tOutput& output ) const
{
	tDateAndTime::StreamOut( output );
	output << m10 << m14;
}

// FUNCTION: STARFLEETOP 0x0055f939
std::string tVerifyClientRequest::tVerifyClientRequestResponse::fn_0055f939() const
{
	return m14;
}

}
