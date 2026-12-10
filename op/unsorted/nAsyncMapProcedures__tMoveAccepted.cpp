#include "Switch/AsyncProcedure.h"
#include "unsorted/nSwitch__tRequestWithResponse.h"
#include "unsorted/nSwitch__tResponse.h"
#include "unsorted/nSwitch__tUniqueName.h"

#include "unsorted/nStoredProcedureArguments__tMetaMapMoveRequest.h"

// Name from the exe's RTTI; only the virtual destructor and the members it destroys are
// recovered.
namespace nAsyncMapProcedures { class tMoveAccepted : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tMoveAccepted();

	protected:
		// HYPOTHESIS: member names are not recovered.
		int field_44;
		nStoredProcedureArguments::tMetaMapMoveRequest::tMetaMapMoveResponse field_48;
		nSwitch::tUniqueName field_90;
	};
}

// FUNCTION: STARFLEETOP 0x005ae013
// FUNCTION: STARFLEETOP 0x005ae02f
nAsyncMapProcedures::tMoveAccepted::~tMoveAccepted()
{
}
