#include "Switch/AsyncProcedure.h"

// Name from the exe's RTTI. Only the destructor is declared; the other members are not
// recovered yet. The namespace opens on the class's line so tools/manifest.py qualifies it.
namespace nAsyncClientSupplyDockProcedures { class tCharacterShipsChanged : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tCharacterShipsChanged();
	};

};

// FUNCTION: STARFLEETOP 0x005f4800
// FUNCTION: STARFLEETOP 0x005f481c
nAsyncClientSupplyDockProcedures::tCharacterShipsChanged::~tCharacterShipsChanged()
{
}
