#include "unsorted/nStoredProcedureArguments__tCreateAICharactersRequest__tCreateAICharactersResponse.h"

using namespace nStoredProcedureArguments;

// FUNCTION: STARFLEETOP 0x00551d27
tCreateAICharactersRequest::tCreateAICharactersResponse::tCreateAICharactersResponse( int32 param_1 )
	: tResponse( param_1 )
{
	// HYPOTHESIS: the argument packs a flag byte in its top byte.
	m_10 = ( (int8u*)&param_1 )[3];
	m_14 = 0;
	m_18 = 0;
	m_1c = 0;
}
