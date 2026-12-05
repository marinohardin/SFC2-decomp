#include "Switch/AsyncProcedure.h"

// Name from the exe's RTTI; only the virtual destructor is recovered.
namespace nAsyncMapProcedures { class tGetHex : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tGetHex();
	};
}

// FUNCTION: STARFLEETOP 0x005abc41
// FUNCTION: STARFLEETOP 0x005abc5d
nAsyncMapProcedures::tGetHex::~tGetHex()
{
}
