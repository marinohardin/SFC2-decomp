#include "Switch/AsyncProcedure.h"

// Name from the exe's RTTI (.?AVtCharacterBidsChanged@nAsyncClientPlayerProcedures@@). Only the
// destructor is declared yet.
namespace nAsyncClientPlayerProcedures
{
	class tCharacterBidsChanged : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tCharacterBidsChanged();
	};
}

using namespace nAsyncClientPlayerProcedures;

// FUNCTION: STARFLEETOP 0x005fc9d8
// FUNCTION: STARFLEETOP 0x005fc9f4
tCharacterBidsChanged::~tCharacterBidsChanged()
{
}
