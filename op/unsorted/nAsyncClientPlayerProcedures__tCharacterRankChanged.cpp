#include "Switch/AsyncProcedure.h"

// Name from the exe's RTTI (.?AVtCharacterRankChanged@nAsyncClientPlayerProcedures@@). Only the
// destructor is declared yet.
namespace nAsyncClientPlayerProcedures
{
	class tCharacterRankChanged : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tCharacterRankChanged();
	};
}

using namespace nAsyncClientPlayerProcedures;

// FUNCTION: STARFLEETOP 0x005fd7d2
// FUNCTION: STARFLEETOP 0x005fd7ee
tCharacterRankChanged::~tCharacterRankChanged()
{
}
