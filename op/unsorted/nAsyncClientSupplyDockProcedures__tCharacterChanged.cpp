#include "Switch/AsyncProcedure.h"

// Name from the exe's RTTI. Only the destructor is declared; the other members are not
// recovered yet. The namespace opens on the class's line so tools/manifest.py qualifies it.
namespace nAsyncClientSupplyDockProcedures { class tCharacterChanged : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tCharacterChanged();
	};

};

// FUNCTION: STARFLEETOP 0x005f45be
// FUNCTION: STARFLEETOP 0x005f45da
nAsyncClientSupplyDockProcedures::tCharacterChanged::~tCharacterChanged()
{
}
