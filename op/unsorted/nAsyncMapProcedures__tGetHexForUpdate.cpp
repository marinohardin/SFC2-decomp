#include "Switch/AsyncProcedure.h"
#include "unsorted/nStoredProcedureArguments__tMetaMapHexRequest.h"

// Name from the exe's RTTI; only the virtual destructor and the members it destroys are
// recovered.
namespace nAsyncMapProcedures { class tGetHexForUpdate : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tGetHexForUpdate();

	protected:
		// HYPOTHESIS: member names are not recovered; the smart pointer's type follows the
		// other procedures' (its tRefCount sits at +0xc).
		tSmartPtr<tObject_005d3679> field_44;
		nStoredProcedureArguments::tMetaMapHexRequest field_48;
	};
}

// FUNCTION: STARFLEETOP 0x005abe69
// FUNCTION: STARFLEETOP 0x005abe85
nAsyncMapProcedures::tGetHexForUpdate::~tGetHexForUpdate()
{
}
