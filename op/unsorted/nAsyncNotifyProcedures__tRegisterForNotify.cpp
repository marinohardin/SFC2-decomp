#include "Switch/AsyncProcedure.h"

// HYPOTHESIS: only the destructor (0x0055f3f1, its own unit) is declared; the layout and base
// are not needed here, the member being the last one.
namespace nStoredProcedureArguments
{

	class tRegisterForNotify
	{
	public:
		virtual ~tRegisterForNotify();
	};

}

// Name from the exe's RTTI (.?AVtRegisterForNotify@nAsyncNotifyProcedures@@).
namespace nAsyncNotifyProcedures { class tRegisterForNotify : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tRegisterForNotify();
	protected:
		int32 field_44;
		// HYPOTHESIS: an address the reference count of which the destructor drops.
		tSmartPtr<tObject_005d3679> field_48;
		nStoredProcedureArguments::tRegisterForNotify field_4c;
	};
}

using namespace nAsyncNotifyProcedures;

// FUNCTION: STARFLEETOP 0x005cb6b6
// FUNCTION: STARFLEETOP 0x005cb6d2
tRegisterForNotify::~tRegisterForNotify()
{
}
