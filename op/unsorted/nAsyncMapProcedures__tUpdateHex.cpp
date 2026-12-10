#include "Switch/AsyncProcedure.h"
#include "unsorted/nStoredProcedureArguments__tMetaMapHexUpdateRequest.h"

// Name from the exe's RTTI; only the virtual destructor and the members it destroys are
// recovered.
namespace nAsyncMapProcedures { class tUpdateHex : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tUpdateHex();

	protected:
		// HYPOTHESIS: member names are not recovered; the smart pointer's type follows the
		// other procedures' (its tRefCount sits at +0xc).
		tSmartPtr<tObject_005d3679> field_44;
		nStoredProcedureArguments::tMetaMapHexUpdateRequest field_48;
	};
}

// FUNCTION: STARFLEETOP 0x005b4ae8
// FUNCTION: STARFLEETOP 0x005b4b04
nAsyncMapProcedures::tUpdateHex::~tUpdateHex()
{
}
