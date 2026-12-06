#include "Switch/AsyncProcedure.h"

// Name from the exe's RTTI; only the virtual destructor is recovered.
namespace nAsyncMapProcedures { class tGetEmpireStatus : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tGetEmpireStatus();
	};
}

// FUNCTION: STARFLEETOP 0x005abaac
// FUNCTION: STARFLEETOP 0x005abac8
nAsyncMapProcedures::tGetEmpireStatus::~tGetEmpireStatus()
{
}
