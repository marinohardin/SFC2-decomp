//	nAsyncChatProcedures__tRequestChatChannels.h
//
//	nAsyncChatProcedures::tRequestChatChannels, a procedure of the chat server.
//
#if !defined( nAsyncChatProcedures__tRequestChatChannels_h )
#define nAsyncChatProcedures__tRequestChatChannels_h

#include "Switch/AsyncProcedure.h"

// Name from the exe's RTTI (.?AVtRequestChatChannels@nAsyncChatProcedures@@).
namespace nAsyncChatProcedures { class tRequestChatChannels : public nSwitch::tAsyncProcedure
	{
	public:
		// HYPOTHESIS: the parameter type; the constructor only stores it.
		tRequestChatChannels( void* param_1 );
		virtual ~tRequestChatChannels();

		// The callback the constructor registers.
		void fn_005c8542( const nDataStore::tBuffer* pBuffer );

	protected:
		void* field_44;
	};
}

#endif
