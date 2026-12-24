// Unit:      unsorted/nStoredProcedureArguments__tGetNumLoggedOnCharactersRequest__tGetNumLoggedOnCharactersRequestResponse.cpp
// Functions: 0x005551ff to 0x00555213, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Meta/Servers/Economy/AsyncEconomyProcedures/nStoredProcedureArguments__tGetNumLoggedOnCharactersRequest.h"
#include "unsorted/nSwitch__tResponse.h"

namespace nStoredProcedureArguments { class tGetNumLoggedOnCharactersRequest::tGetNumLoggedOnCharactersRequestResponse : public nSwitch::tResponse
	{
	public:
		tGetNumLoggedOnCharactersRequestResponse( int32 param_1, int32 param_2 );

		// HYPOTHESIS: the meaning; the second argument of 0x00555213, presumably the count.
		int32 m_10;
	};

}

// FUNCTION: STARFLEETOP 0x00555213
nStoredProcedureArguments::tGetNumLoggedOnCharactersRequest::tGetNumLoggedOnCharactersRequestResponse::tGetNumLoggedOnCharactersRequestResponse( int32 param_1, int32 param_2 )
	: tResponse( param_1 ),
	  m_10( param_2 )
{
}
