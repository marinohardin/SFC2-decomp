#include "Switch/AsyncProcedure.h"

namespace nAsyncClientMissionProcedures
{

	// Name from the exe's RTTI. Only the destructor is declared; the other members are not
	// recovered yet.
	class tReceiveMissionLists : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tReceiveMissionLists();
	};

};

using namespace nAsyncClientMissionProcedures;

// FUNCTION: STARFLEETOP 0x005ec6dc
// FUNCTION: STARFLEETOP 0x005ec6f8
tReceiveMissionLists::~tReceiveMissionLists()
{
}
