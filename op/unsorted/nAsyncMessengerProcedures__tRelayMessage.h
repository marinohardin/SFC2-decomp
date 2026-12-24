//	nAsyncMessengerProcedures__tRelayMessage.h
#if !defined( nAsyncMessengerProcedures__tRelayMessage_h )
#define nAsyncMessengerProcedures__tRelayMessage_h

#include "Switch/AsyncProcedure.h"
#include "unsorted/tMetaMessage.h"

// Name from the exe's RTTI (.?AVtRelayMessage@nAsyncMessengerProcedures@@). HYPOTHESIS: only the
// size the relay allocates and the message the destructor destroys are known.
namespace nAsyncMessengerProcedures { class tRelayMessage : public nSwitch::tAsyncProcedure
	{
	public:
		tRelayMessage();
		virtual ~tRelayMessage();

		tMetaMessage field_44;
		unsigned char field_7c[ 0x80 - 0x7c ];
	};
}

#endif
