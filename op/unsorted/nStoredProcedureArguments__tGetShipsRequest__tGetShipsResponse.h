//	nStoredProcedureArguments__tGetShipsRequest__tGetShipsResponse.h
//
//	Names from the exe's RTTI: the request (.?AVtGetShipsRequest@nStoredProcedureArguments@@,
//	base nSwitch::tRequestWithResponse, vftable 0x007b1abc, constructors 0x00558a7c,
//	0x00558abe, 0x00558b24 and 0x00558b9c, destructor 0x00558c03) and its nested response
//	(base nSwitch::tResponse, vftable 0x007b1aac, constructor 0x005589c1, destructor
//	0x00558a09). The request is declared nowhere else, so it is declared here with its nested
//	class.
//
#if !defined( nStoredProcedureArguments__tGetShipsRequest__tGetShipsResponse_h )
#define nStoredProcedureArguments__tGetShipsRequest__tGetShipsResponse_h

#include "Common/Database/DatabaseID.h"
#include "unsorted/nSwitch__tRequestWithResponse.h"
#include "unsorted/nSwitch__tResponse.h"
#include "unsorted/tShip.h"
#include <vector>




// The namespace opens on the class's line, the form tools/manifest.py reads.
namespace nStoredProcedureArguments { class tGetShipsRequest : public nSwitch::tRequestWithResponse
	{
	public:
		// Defined below the request: nAsyncClientShipProcedures declares a class of the same
		// name.
		class tGetShipsResponse;

		// HYPOTHESIS: the arguments of the constructors that take any are read from their code;
		// their names and meanings are not recovered.
		tGetShipsRequest();
		tGetShipsRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2 );
		tGetShipsRequest( const nDatabase::tID& param_1, tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2 );
		tGetShipsRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, const std::vector<nDatabase::tID>& param_3 );
		virtual ~tGetShipsRequest();

		// Slots 1 and 2 are 0x00558c3e and 0x00558c5d, shared with tKillCharactersRequest:
		// the base's stream slot, then +0x18 through 0x0053d6fe / 0x0053d754.
		virtual	void StreamOut( nDataStore::tOutput& output ) const;
		virtual	void StreamIn( nDataStore::tInput& input );

	protected:
		// HYPOTHESIS: the type, as tKillCharactersRequest declares it.
		std::vector<nDatabase::tID> field_18;
	}; }



namespace nStoredProcedureArguments { class tGetShipsRequest::tGetShipsResponse : public nSwitch::tResponse
	{
	public:
		tGetShipsResponse();
		tGetShipsResponse( const tGetShipsRequest* pRequest );
		// The destructor is the implicit one: 0x00587a13 expands it in place.

		// 0x00558a3e: the member at +0x10 through 0x0053e8db; 0x00558a5d: tResponse's slot 2
		// (0x00716280), then the member through 0x0053e950. tStoreShipsRequest streams its
		// member at +0x18 with the same two helpers.
		virtual	void StreamOut( nDataStore::tOutput& output ) const;
		virtual	void StreamIn( nDataStore::tInput& input );

	protected:
		// The helpers stream tTeamMissionCompleteResults's vector of tShip at +0x20, whose type
		// its exact copy constructor 0x0053d27e confirms.
		std::vector<tShip> field_10;
	}; }

typedef char nStoredProcedureArguments_tGetShipsRequest_size_is_0x28[ sizeof( nStoredProcedureArguments::tGetShipsRequest ) == 0x28 ? 1 : -1 ];
// HYPOTHESIS: the response's size; no member streams after +0x10.
typedef char nStoredProcedureArguments_tGetShipsResponse_size_is_0x20[ sizeof( nStoredProcedureArguments::tGetShipsRequest::tGetShipsResponse ) == 0x20 ? 1 : -1 ];

#endif
