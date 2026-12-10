#include "Switch/AsyncProcedure.h"
#include "unsorted/nSwitch__tRequestWithResponse.h"
#include "unsorted/tHexPoint.h"

namespace nStoredProcedureArguments
{
	// HYPOTHESIS: the name is the symbol table's for the procedure's request; the destructor
	// shows only the base and a tHexPoint at +0x1c. The member at +0x18 is not recovered.
	class tGetNearestBaseRequest : public nSwitch::tRequestWithResponse
	{
	public:
		virtual	void StreamOut( nDataStore::tOutput& output ) const;
		virtual	void StreamIn( nDataStore::tInput& input );

		int field_18;
		tHexPoint field_1c;
	};
};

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
