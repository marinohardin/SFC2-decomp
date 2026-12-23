// Unit:      unsorted/nStoredProcedureArguments__tCampaignInfoRequest.cpp
// Functions: 0x0055febf to 0x0055ff41, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nStoredProcedureArguments__tCampaignInfoRequest.h"
#include "unsorted/nSwitch__tAddress.h"

namespace nStoredProcedureArguments
{

// FUNCTION: STARFLEETOP 0x0055feed
tCampaignInfoRequest::tCampaignInfoRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2 )
	: tRequestWithResponse( replyAddress, param_2 )
{
}

}
