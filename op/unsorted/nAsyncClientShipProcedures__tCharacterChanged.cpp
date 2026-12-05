#include "Switch/AsyncProcedure.h"

namespace nAsyncClientShipProcedures
{

	// Name from the exe's RTTI. Only the destructor is declared; the other members are not
	// recovered yet.
	class tCharacterChanged : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tCharacterChanged();
	};

};

using namespace nAsyncClientShipProcedures;

// FUNCTION: STARFLEETOP 0x005f1a5f
// FUNCTION: STARFLEETOP 0x005f1a7b
tCharacterChanged::~tCharacterChanged()
{
}
