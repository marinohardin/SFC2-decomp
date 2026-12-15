#include "Switch/AsyncProcedure.h"
#include "unsorted/nSwitch__tRequestWithResponse.h"
#include "unsorted/tHexPoint.h"

#include "unsorted/nStoredProcedureArguments__tGetNearestBaseRequest.h"
// The class is in unsorted/nStoredProcedureArguments__tGetNearestBaseRequest.h; empty lines keep the line numbers.













// Name from the exe's RTTI; only the virtual destructor and the members it destroys are
// recovered.
namespace nAsyncMapProcedures { class tGetNearestBase : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tGetNearestBase();

	protected:
		// HYPOTHESIS: member names are not recovered.
		int field_44;
		nStoredProcedureArguments::tGetNearestBaseRequest field_48;
	};
}

// FUNCTION: STARFLEETOP 0x005ac10c
// FUNCTION: STARFLEETOP 0x005ac128
nAsyncMapProcedures::tGetNearestBase::~tGetNearestBase()
{
}
