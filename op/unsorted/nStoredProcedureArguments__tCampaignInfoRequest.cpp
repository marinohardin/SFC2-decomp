// Unit:      unsorted/nStoredProcedureArguments__tCampaignInfoRequest.cpp
// Functions: 0x0055febf to 0x0055ff41, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nStoredProcedureArguments__tCampaignInfoRequest.h"
#include "unsorted/nSwitch__tAddress.h"
#include "unsorted/fn_004bd431_Object.h"

// HYPOTHESIS: a global object that nothing else refers to; its name is not known.
// FUNCTION: STARFLEETOP 0x0055feb3 _$E24
fn_004bd431_Object g_0055feb3_object;

namespace nStoredProcedureArguments
{

// FUNCTION: STARFLEETOP 0x0055febf
tCampaignInfoRequest::tCampaignInfoRequest()
{
}

// The deleting destructor is written out.
// FUNCTION: STARFLEETOP 0x0055fed1
tCampaignInfoRequest* tCampaignInfoRequest::scalar_deleting_destructor( unsigned char flags )
{
	this->tCampaignInfoRequest::~tCampaignInfoRequest();
	if( flags & 1 )
		::operator delete( this );
	return this;
}

// FUNCTION: STARFLEETOP 0x0055feed
tCampaignInfoRequest::tCampaignInfoRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2 )
	: tRequestWithResponse( replyAddress, param_2 )
{
}

// FUNCTION: STARFLEETOP 0x0055ff41
tCampaignInfoRequest::~tCampaignInfoRequest()
{
}

}
