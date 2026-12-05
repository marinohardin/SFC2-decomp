#include "Switch/AsyncProcedure.h"

// Name from the exe's RTTI (.?AVtGetSupplyDockInfo@nAsyncClientPlayerProcedures@@). Only the
// destructor is declared yet.
namespace nAsyncClientPlayerProcedures
{
	class tGetSupplyDockInfo : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tGetSupplyDockInfo();
	};
}

using namespace nAsyncClientPlayerProcedures;

// FUNCTION: STARFLEETOP 0x005fdae8
// FUNCTION: STARFLEETOP 0x005fdb04
tGetSupplyDockInfo::~tGetSupplyDockInfo()
{
}
