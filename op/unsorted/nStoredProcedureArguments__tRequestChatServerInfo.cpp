//	nStoredProcedureArguments__tRequestChatServerInfo.cpp
//
//	The request for the chat server's address (nStoredProcedureArguments::tRequestChatServerInfo).
//
#include "unsorted/nStoredProcedureArguments__tRequestChatServerInfo__tRequestChatServerInfoResponse.h"
#include "unsorted/nSwitch__tAddress.h"

namespace nStoredProcedureArguments
{

// FUNCTION: STARFLEETOP 0x0055dbdf
tRequestChatServerInfo::tRequestChatServerInfo()
{
}

// FUNCTION: STARFLEETOP 0x0055dc0d
tRequestChatServerInfo::tRequestChatServerInfo( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2 )
	: tRequestWithResponse( replyAddress, param_2 )
{
}

// FUNCTION: STARFLEETOP 0x0055dbf1
// FUNCTION: STARFLEETOP 0x0055dc61
tRequestChatServerInfo::~tRequestChatServerInfo()
{
}

}
