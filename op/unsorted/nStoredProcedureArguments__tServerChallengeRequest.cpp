// Unit:      unsorted/nStoredProcedureArguments__tServerChallengeRequest.cpp
// Functions: 0x0055f824 to 0x0055f8a6, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nSwitch__tRequestWithResponse.h"
#include "unsorted/nSwitch__tAddress.h"

namespace nStoredProcedureArguments
{

	// HYPOTHESIS: only the constructor is declared; RTTI names the class.
	class tServerChallengeRequest : public nSwitch::tRequestWithResponse
	{
	public:
		tServerChallengeRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2 );
	};

// FUNCTION: STARFLEETOP 0x0055f852
tServerChallengeRequest::tServerChallengeRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2 )
	: tRequestWithResponse( replyAddress, param_2 )
{
}

}
