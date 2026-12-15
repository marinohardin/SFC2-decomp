//	nStoredProcedureArguments__tRequestChatServerInfo__tRequestChatServerInfoResponse.h
//
//	Names from the exe's RTTI: the request (.?AVtRequestChatServerInfo@nStoredProcedureArguments@@,
//	base nSwitch::tRequestWithResponse, vftable 0x007b1d54, constructors 0x0055dbdf and
//	0x0055dc0d, destructor 0x0055dc61) and its nested response
//	(.?AVtRequestChatServerInfoResponse@tRequestChatServerInfo@nStoredProcedureArguments@@,
//	base nSwitch::tResponse, vftable 0x007b4518, constructor 0x005c88e8, destructor 0x005c8950).
//	The request is declared nowhere else, so it is declared here with its nested class.
//
#if !defined( nStoredProcedureArguments__tRequestChatServerInfo__tRequestChatServerInfoResponse_h )
#define nStoredProcedureArguments__tRequestChatServerInfo__tRequestChatServerInfoResponse_h

#include "Common/DateAndTime.h"
#include "Common/DataStore/Streamable.h"
#include "unsorted/nSwitch__tRequestWithResponse.h"

#include <string>

namespace nStoredProcedureArguments
{

// The request's stream slots are 0x0055f8b1 and 0x0055f8bd, shared with tCauseTurnBreak: the
// base's only, so it has no member of its own.
class tRequestChatServerInfo : public nSwitch::tRequestWithResponse
{
public:
	// HYPOTHESIS: the base. RTTI gives nSwitch::tResponse; the response's StreamOut 0x0055dac5
	// starts with a call to a body the exe shares with tDateAndTime::StreamOut, which the exact
	// rebuild makes as a base call, so tDateAndTime stands in until tResponse declares its
	// stream slots.
	class tRequestChatServerInfoResponse : public tDateAndTime
	{
	public:
		tRequestChatServerInfoResponse();
		virtual ~tRequestChatServerInfoResponse();

		virtual void vfunction2( nDataStore::tOutput& output ) const;
		virtual void vfunction3( nDataStore::tInput& input );

	protected:
		// HYPOTHESIS: a streamable sub-object of 0x50 bytes; its class is not known yet.
		char f10[0x50];
		std::string f60;
		std::string f70;
	};

	// HYPOTHESIS: one of the two constructors takes no argument; the other's arguments are not
	// recovered.
	tRequestChatServerInfo();
	virtual ~tRequestChatServerInfo();

	virtual void StreamOut( nDataStore::tOutput& output ) const;
	virtual void StreamIn( nDataStore::tInput& input );
};

}

typedef char nStoredProcedureArguments_tRequestChatServerInfo_size_is_0x18[ sizeof( nStoredProcedureArguments::tRequestChatServerInfo ) == 0x18 ? 1 : -1 ];
// HYPOTHESIS: the response's size; no member streams after the second string.
typedef char nStoredProcedureArguments_tRequestChatServerInfoResponse_size_is_0x80[ sizeof( nStoredProcedureArguments::tRequestChatServerInfo::tRequestChatServerInfoResponse ) == 0x80 ? 1 : -1 ];

#endif
