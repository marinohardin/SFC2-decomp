#include "Switch/AsyncProcedure.h"
#include "unsorted/nSwitch__tRequestWithResponse.h"
#include "unsorted/nSwitch__tResponse.h"
#include "unsorted/nSwitch__tUniqueName.h"

namespace nStoredProcedureArguments
{
	// HYPOTHESIS: names from the exe's RTTI; the request's base follows the other requests'.
	// Only the response's destructor and its size (0x48, from the member after it in the
	// procedure) are used.
	class tMetaMapMoveRequest : public nSwitch::tRequestWithResponse
	{
	public:
		class tMetaMapMoveResponse : public nSwitch::tResponse
		{
		public:
			virtual ~tMetaMapMoveResponse();

			virtual	void StreamOut( nDataStore::tOutput& output ) const;
			virtual	void StreamIn( nDataStore::tInput& input );

			int8u field_10[0x38];
		};
	};
};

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
