#include "Switch/AsyncProcedure.h"

// Name from the exe's RTTI (.?AVtCharacterMedalsChanged@nAsyncClientPlayerProcedures@@). Only the
// destructor is declared yet.
namespace nAsyncClientPlayerProcedures
{
	class tCharacterMedalsChanged : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tCharacterMedalsChanged();
	};
}

using namespace nAsyncClientPlayerProcedures;

// FUNCTION: STARFLEETOP 0x005fd134
// FUNCTION: STARFLEETOP 0x005fd150
tCharacterMedalsChanged::~tCharacterMedalsChanged()
{
}
