//	nStoredProcedureArguments__tGetCharacterOpenBidShipIDsRequest__tGetCharacterOpenBidShipIDsResponse.h
//
//	Names from the exe's RTTI: the request
//	(.?AVtGetCharacterOpenBidShipIDsRequest@nStoredProcedureArguments@@, base
//	nSwitch::tRequestWithResponse, vftable 0x007b161c, constructors 0x00552f26 and 0x00552fae,
//	destructor 0x00552f79) and its nested response (base nSwitch::tResponse, vftable
//	0x007b160c, constructor 0x00552eac, destructor 0x00552ef1). The request is declared
//	nowhere else, so it is declared here with its nested class.
//
#if !defined( nStoredProcedureArguments__tGetCharacterOpenBidShipIDsRequest__tGetCharacterOpenBidShipIDsResponse_h )
#define nStoredProcedureArguments__tGetCharacterOpenBidShipIDsRequest__tGetCharacterOpenBidShipIDsResponse_h

#include "Common/Database/DatabaseID.h"
#include "unsorted/nSwitch__tRequestWithResponse.h"
#include "unsorted/nSwitch__tResponse.h"
#include <vector>

// One line each, so tools/manifest.py qualifies the classes with their namespace.
namespace nStoredProcedureArguments { class tGetCharacterOpenBidShipIDsRequest : public nSwitch::tRequestWithResponse
	{
	public:
		class tGetCharacterOpenBidShipIDsResponse;

		// HYPOTHESIS: the second constructor's parameter names; its types are those of
		// 0x00552fae.
		tGetCharacterOpenBidShipIDsRequest();
		tGetCharacterOpenBidShipIDsRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, const nDatabase::tID& id );
		// The destructor is the implicit one. 0x00552f79 destroys field_18 and the base
		// without storing the vftable, which a written empty destructor does here.

		// Slots 1 and 2 are 0x0054d061 and 0x0054d042, shared with tMetaMapHexRequest: the
		// base's stream slot, then the streamable at +0x18.
		virtual	void StreamOut( nDataStore::tOutput& output ) const;
		virtual	void StreamIn( nDataStore::tInput& input );

	protected:
		// HYPOTHESIS: the character's identifier, and so the class's size.
		nDatabase::tID field_18;
	};

}

namespace nStoredProcedureArguments { class tGetCharacterOpenBidShipIDsRequest::tGetCharacterOpenBidShipIDsResponse : public nSwitch::tResponse
	{
	public:
		tGetCharacterOpenBidShipIDsResponse();
		// The destructor is the implicit one: 0x00552ef1 stores no vftable.

		// 0x0055921a: the member at +0x10 through 0x0053d6fe; 0x00559239: tResponse's
		// slot 2 (0x00716280), then the member through 0x0053d754.
		virtual	void StreamOut( nDataStore::tOutput& output ) const;
		virtual	void StreamIn( nDataStore::tInput& input );

	protected:
		// HYPOTHESIS: the ship identifiers, as tGetClientCharacterRequest declares the
		// member it streams with 0x0053d6fe.
		std::vector<nDatabase::tID> field_10;
	};

}

// HYPOTHESIS: both sizes; no member streams after the ones declared.
typedef char nStoredProcedureArguments_tGetCharacterOpenBidShipIDsRequest_size_is_0x28[ sizeof( nStoredProcedureArguments::tGetCharacterOpenBidShipIDsRequest ) == 0x28 ? 1 : -1 ];
typedef char nStoredProcedureArguments_tGetCharacterOpenBidShipIDsResponse_size_is_0x20[ sizeof( nStoredProcedureArguments::tGetCharacterOpenBidShipIDsRequest::tGetCharacterOpenBidShipIDsResponse ) == 0x20 ? 1 : -1 ];

#endif
