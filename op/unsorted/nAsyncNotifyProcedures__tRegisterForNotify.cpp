#include "Switch/AsyncProcedure.h"

#include "unsorted/nStoredProcedureArguments__tRegisterForNotify.h"
// The class is in unsorted/nStoredProcedureArguments__tRegisterForNotify.h; empty lines keep the line numbers.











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
nAsyncNotifyProcedures::tRegisterForNotify::~tRegisterForNotify()
{
}
