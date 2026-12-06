#include "Switch/AsyncProcedure.h"

namespace nAsyncClientCharacterProcedures
{

	// Name from the exe's RTTI. Only the destructor is declared; the other members are not
	// recovered yet.
	class tCharacterCreated : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tCharacterCreated();
	};

};

using namespace nAsyncClientCharacterProcedures;

// FUNCTION: STARFLEETOP 0x005f0a03
// FUNCTION: STARFLEETOP 0x005f0a1f
tCharacterCreated::~tCharacterCreated()
{
}
