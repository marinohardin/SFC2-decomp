#include "Switch/AsyncProcedure.h"

// Name from the exe's RTTI (.?AVtRequestServerInfo@nAsyncChatProcedures@@).
namespace nAsyncChatProcedures
{
	class tRequestServerInfo : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tRequestServerInfo();
	};
}

using namespace nAsyncChatProcedures;

// FUNCTION: STARFLEETOP 0x005c87b4
// FUNCTION: STARFLEETOP 0x005c87d0
tRequestServerInfo::~tRequestServerInfo()
{
}
