//	nStoredProcedureArguments__tMetaMapMoveRequest.h
//
//	Names from the exe's RTTI. Shared by the units that hold a request or a response by value.
//
#if !defined( nStoredProcedureArguments__tMetaMapMoveRequest_h )
#define nStoredProcedureArguments__tMetaMapMoveRequest_h

#include "unsorted/nSwitch__tRequestWithResponse.h"
#include "unsorted/nSwitch__tResponse.h"

namespace nStoredProcedureArguments
{

// HYPOTHESIS: RTTI names both classes; the request's base follows the other requests'.
// nAsyncDatabaseProcedure::tMoveRequest holds a request at +0x48 with its next member at +0x90;
// nAsyncMapProcedures::tMoveAccepted holds a response at +0x48 with its next member at +0x90.
// The members of either are not recovered.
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

	virtual ~tMetaMapMoveRequest();
	virtual void StreamOut( nDataStore::tOutput& output ) const;
	virtual void StreamIn( nDataStore::tInput& input );

	int8u field_18[0x30];
};

}

#endif
