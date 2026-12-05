#include "Switch/AsyncProcedure.h"

namespace nAsyncClientMissionProcedures
{

	// Name from the exe's RTTI. Only the destructor is declared; the other members are not
	// recovered yet.
	class tReadyToPlayResponseMsg : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tReadyToPlayResponseMsg();
	};

};

using namespace nAsyncClientMissionProcedures;

// FUNCTION: STARFLEETOP 0x005ec46a
// FUNCTION: STARFLEETOP 0x005ec486
tReadyToPlayResponseMsg::~tReadyToPlayResponseMsg()
{
}
