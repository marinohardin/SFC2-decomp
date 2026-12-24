//	nAsyncChatProcedures__tRequestServerInfo.h
//
//	Name from the exe's RTTI (.?AVtRequestServerInfo@nAsyncChatProcedures@@), vftable 0x007b44fc.
//	The constructor is 0x005c874c; scalar deleting destructor 0x005c87b4, destructor 0x005c87d0.
//
#if !defined( nAsyncChatProcedures__tRequestServerInfo_h )
#define nAsyncChatProcedures__tRequestServerInfo_h

#include "Switch/AsyncProcedure.h"

namespace nAsyncChatProcedures { class tRequestServerInfo : public nSwitch::tAsyncProcedure
	{
	public:
		tRequestServerInfo( void* relay );
		virtual ~tRequestServerInfo();
		// HYPOTHESIS: the callback for the message the constructor registers, 4.
		void fn_005c87db( const nDataStore::tBuffer* buffer );

	private:
		// HYPOTHESIS: the relay that starts the procedure; its type is not recovered.
		void* field_44;
	};
}

#endif
