#include "Switch/AsyncProcedure.h"

// Name from the exe's RTTI (.?AVtCharacterPrestigeChanged@nAsyncClientPlayerProcedures@@). Only the
// destructor is declared yet.
namespace nAsyncClientPlayerProcedures
{
	class tCharacterPrestigeChanged : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tCharacterPrestigeChanged();
	};
}

using namespace nAsyncClientPlayerProcedures;

// FUNCTION: STARFLEETOP 0x005fd44a
// FUNCTION: STARFLEETOP 0x005fd466
tCharacterPrestigeChanged::~tCharacterPrestigeChanged()
{
}
