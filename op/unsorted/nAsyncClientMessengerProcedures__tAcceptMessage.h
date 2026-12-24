//	nAsyncClientMessengerProcedures__tAcceptMessage.h
//
//	Name from the exe's RTTI (.?AVtAcceptMessage@nAsyncClientMessengerProcedures@@), vftable
//	0x007b5d1c. The constructor is 0x006012bc; scalar deleting destructor 0x0060131c, destructor
//	0x00601338.
//
#if !defined( nAsyncClientMessengerProcedures__tAcceptMessage_h )
#define nAsyncClientMessengerProcedures__tAcceptMessage_h

#include "Switch/AsyncProcedure.h"

namespace nAsyncClientMessengerProcedures { class tAcceptMessage : public nSwitch::tAsyncProcedure
	{
	public:
		tAcceptMessage();
		virtual ~tAcceptMessage();
		// HYPOTHESIS: the callback for the message the constructor registers, 2.
		void fn_00601343( const nDataStore::tBuffer* buffer );
	};
}

#endif
