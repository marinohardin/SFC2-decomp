//	nStoredProcedureArguments__tMetaMapMoveRequest.h
//
//	Names from the exe's RTTI. Shared by the units that hold a request or a response by value.
//
#if !defined( nStoredProcedureArguments__tMetaMapMoveRequest_h )
#define nStoredProcedureArguments__tMetaMapMoveRequest_h

#include <string>

#include "Common/Database/DatabaseID.h"
#include "unsorted/tHexPoint.h"
#include "unsorted/nSwitch__tRequestWithResponse.h"
#include "unsorted/nSwitch__tResponse.h"

namespace nStoredProcedureArguments
{

// HYPOTHESIS: RTTI names both classes; the request's base follows the other requests'.
// nAsyncDatabaseProcedure::tMoveRequest holds a request at +0x48 and nAsyncMapProcedures::tMoveRequest
// holds one at +0x48 as its last member;
// nAsyncMapProcedures::tMoveAccepted holds a response at +0x48 with its next member at +0x90.
// The response's members are the three its destructor (0x0054dd83) destroys, the gaps between
// them are not recovered.
class tMetaMapMoveRequest : public nSwitch::tRequestWithResponse
{
public:
	class tMetaMapMoveResponse : public nSwitch::tResponse
	{
	public:
		tMetaMapMoveResponse();
		// HYPOTHESIS: 0x0054ddd5 takes the four members' values in member order; the
		// parameters' names are not known.
		tMetaMapMoveResponse( const nDatabase::tID& param_1, const tHexPoint& param_2, int32 param_3, const std::string& param_4 );
		// The destructor (0x0054dd83) is the compiler's own: it stores no vftable pointer.

		virtual	void StreamOut( nDataStore::tOutput& output ) const;
		virtual	void StreamIn( nDataStore::tInput& input );

		nDatabase::tID field_10;
		tHexPoint field_20;
		// The constructor (0x0054dcf0) stores a zero dword here.
		int32 field_34;
		std::string field_38;
	};

	tMetaMapMoveRequest();
	// HYPOTHESIS: 0x0054df93 takes the three members' values in member order; the parameters'
	// names are not known.
	tMetaMapMoveRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, const nDatabase::tID& param_3, const tHexPoint& param_4, int32 param_5 );
	// The destructor is implicit: 0x0054df4f stores no vtable pointer before it destroys
	// +0x28 and +0x18 and calls the base's. The unit claims it by its decorated symbol.
	virtual void StreamOut( nDataStore::tOutput& output ) const;
	virtual void StreamIn( nDataStore::tInput& input );

	// The constructor 0x0054def0 and the destructor 0x0054df4f build and destroy these two.
	nDatabase::tID field_18;
	tHexPoint field_28;
	// HYPOTHESIS: the type; the constructor leaves it unset. nAsyncMapProcedures::tMoveRequest
	// holds a request at +0x48 and is allocated with 0x88 bytes, so the size is 0x40.
	int32 field_3c;
};

}

#endif
