#include "Switch/AsyncProcedure.h"

namespace nAsyncClientMissionProcedures
{

	// Name from the exe's RTTI. Only the destructor is declared; the other members are not
	// recovered yet.
	class tHostNewMissionMsg : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tHostNewMissionMsg();
	};

};

using namespace nAsyncClientMissionProcedures;

// FUNCTION: STARFLEETOP 0x005ebf97
// FUNCTION: STARFLEETOP 0x005ebfb3
tHostNewMissionMsg::~tHostNewMissionMsg()
{
}
