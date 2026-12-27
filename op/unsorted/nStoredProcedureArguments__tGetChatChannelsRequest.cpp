// Unit:      unsorted/nStoredProcedureArguments__tGetChatChannelsRequest.cpp
// Functions: 0x0055d2b7 to 0x0055d339, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nStoredProcedureArguments__tGetChatChannelsRequest.h"
#include "unsorted/nSwitch__tAddress.h"

namespace nStoredProcedureArguments
{

// FUNCTION: STARFLEETOP 0x0055d2b7
tGetChatChannelsRequest::tGetChatChannelsRequest()
{
}

// The deleting destructor is written out; the destructor it calls is at 0x0055d339.
// FUNCTION: STARFLEETOP 0x0055d2c9
tGetChatChannelsRequest* tGetChatChannelsRequest::scalar_deleting_destructor( unsigned char flags )
{
	this->tGetChatChannelsRequest::~tGetChatChannelsRequest();
	if( flags & 1 )
		::operator delete( this );
	return this;
}

// FUNCTION: STARFLEETOP 0x0055d2e5
tGetChatChannelsRequest::tGetChatChannelsRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2 )
	: tRequestWithResponse( replyAddress, param_2 )
{
}

// FUNCTION: STARFLEETOP 0x0055d339
tGetChatChannelsRequest::~tGetChatChannelsRequest()
{
}

}
