#include "Switch/AsyncProcedure.h"

namespace nAsyncClientMissionProcedures
{

	// Name from the exe's RTTI. Only the destructor is declared; the other members are not
	// recovered yet.
	class tPlayNewMissionMsg : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tPlayNewMissionMsg();
	};

};

using namespace nAsyncClientMissionProcedures;

// FUNCTION: STARFLEETOP 0x005ec228
// FUNCTION: STARFLEETOP 0x005ec244
tPlayNewMissionMsg::~tPlayNewMissionMsg()
{
}
