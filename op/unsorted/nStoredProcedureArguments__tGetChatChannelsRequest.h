//	nStoredProcedureArguments__tGetChatChannelsRequest.h
//
//	The request for the chat channels, and its response. Only what the rebuilt functions need is
//	declared yet.
//
#if !defined( nStoredProcedureArguments__tGetChatChannelsRequest_h )
#define nStoredProcedureArguments__tGetChatChannelsRequest_h

#pragma once

#include <string>
#include <vector>

#include "unsorted/nSwitch__tRequestWithResponse.h"
#include "unsorted/nSwitch__tResponse.h"
#include "unsorted/tChatChannel.h"

namespace nStoredProcedureArguments
{

	// Name from the exe's RTTI (.?AVtGetChatChannelsRequest@nStoredProcedureArguments@@).
	class tGetChatChannelsRequest : public nSwitch::tRequestWithResponse
	{
	public:
		tGetChatChannelsRequest();
		tGetChatChannelsRequest* scalar_deleting_destructor( unsigned char flags );
		tGetChatChannelsRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2 );
		virtual ~tGetChatChannelsRequest();

		virtual	void StreamOut( nDataStore::tOutput& output ) const;
		virtual	void StreamIn( nDataStore::tInput& input );

		// Name from the exe's RTTI. The vector destructor 0x005bd3db steps by 0x2c, the size of
		// tChatChannel, and destroys each element through its virtual destructor.
		class tResponse : public nSwitch::tResponse
		{
		public:
			tResponse();
			// The destructor is the compiler's own; the original's deleting destructor is
			// written out (see the unit).
			tResponse* scalar_deleting_destructor( unsigned char flags );

			virtual	void StreamOut( nDataStore::tOutput& output ) const;
			virtual	void StreamIn( nDataStore::tInput& input );

			std::vector< tChatChannel > m_10;
			std::string m_20;
		};
	};

};

#endif
