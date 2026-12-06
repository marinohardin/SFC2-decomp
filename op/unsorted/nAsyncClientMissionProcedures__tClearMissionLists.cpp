#include "Switch/AsyncProcedure.h"

namespace nAsyncClientMissionProcedures
{

	// Name from the exe's RTTI. Only the destructor is declared; the other members are not
	// recovered yet.
	class tClearMissionLists : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tClearMissionLists();
	};

};

using namespace nAsyncClientMissionProcedures;

// FUNCTION: STARFLEETOP 0x005eb8db
// FUNCTION: STARFLEETOP 0x005eb8f7
tClearMissionLists::~tClearMissionLists()
{
}
