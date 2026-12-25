//	nStoredProcedureArguments__tStoreShipsRequest__tStoreShipsResponse.h
//
//	The response of tStoreShipsRequest. Name from the exe's RTTI. Its functions are in
//	unsorted/nStoredProcedureArguments__tStoreShipsRequest__tStoreShipsResponse.cpp.
//
#if !defined( nStoredProcedureArguments__tStoreShipsRequest__tStoreShipsResponse_h )
#define nStoredProcedureArguments__tStoreShipsRequest__tStoreShipsResponse_h

#include <vector>

#include "unsorted/nStoredProcedureArguments__tStoreShipsRequest.h"
#include "unsorted/nSwitch__tResponse.h"

// MATCH-ONLY: the vector of ships at +0x10, which the constructor and the destructor build and
// destroy; the conversions keep the casts the stream functions make from the member's address.
struct fn_0055a99c_ships : public std::vector<tShip>
{
	operator void*() const { return (void*)this; }
	operator std::vector<tShip>*() const { return (std::vector<tShip>*)this; }
};

// HYPOTHESIS: only the offsets of the two members are known, from the stream functions.
namespace nStoredProcedureArguments { class tStoreShipsRequest::tStoreShipsResponse : public nSwitch::tResponse
	{
	public:
		tStoreShipsResponse();
		// HYPOTHESIS: built from the request answered; its ID at +0x28 is copied.
		tStoreShipsResponse( const tStoreShipsRequest* pRequest );
		void fn_0055a99c( nDataStore::tOutput& output ) const;
		void fn_0055a9c7( nDataStore::tInput& input );

		fn_0055a99c_ships field_10;
		nDatabase::tID field_20;
	};
}

#endif
