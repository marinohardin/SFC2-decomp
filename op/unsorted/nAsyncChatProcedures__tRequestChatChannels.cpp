#include "Switch/AsyncProcedure.h"

// Name from the exe's RTTI (.?AVtRequestChatChannels@nAsyncChatProcedures@@).
namespace nAsyncChatProcedures
{
	class tRequestChatChannels : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tRequestChatChannels();
	};
}

using namespace nAsyncChatProcedures;

// FUNCTION: STARFLEETOP 0x005c851b
// FUNCTION: STARFLEETOP 0x005c8537
tRequestChatChannels::~tRequestChatChannels()
{
}
