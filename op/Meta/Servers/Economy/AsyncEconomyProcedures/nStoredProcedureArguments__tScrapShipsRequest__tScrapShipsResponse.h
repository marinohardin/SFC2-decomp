//	nStoredProcedureArguments__tScrapShipsRequest__tScrapShipsResponse.h
//
//	nStoredProcedureArguments::tScrapShipsRequest::tScrapShipsResponse, the response to the
//	economy server's request to scrap ships. Name from the exe's RTTI
//	(.?AVtScrapShipsResponse@tScrapShipsRequest@nStoredProcedureArguments@@, derived from
//	nSwitch::tResponse); its vtable is 0x007b1a2c. Its constructor is 0x0055769f; the destructor
//	is the implicit one, which 0x005a7296 inlines (the vector's destructor 0x0053d691, then
//	tResponse's).

#if !defined( nStoredProcedureArguments__tScrapShipsRequest__tScrapShipsResponse_h )
#define nStoredProcedureArguments__tScrapShipsRequest__tScrapShipsResponse_h

#include <vector>
#include "Common/BaseTypes.h"
#include "Common/Database/DatabaseID.h"
#include "unsorted/nSwitch__tResponse.h"
#include "Meta/Servers/Economy/AsyncEconomyProcedures/nStoredProcedureArguments__tScrapShipsRequest.h"

	// Defined outside tScrapShipsRequest so that the manifest reads the qualified name; the
	// namespace opens on the class's line so that the manifest qualifies it.
namespace nStoredProcedureArguments { class tScrapShipsRequest::tScrapShipsResponse : public nSwitch::tResponse
	{
	public:
		// HYPOTHESIS: passed on to tResponse's constructor, whose argument is not used.
		// 0x0055769f calls tResponse's constructor without arguments and then builds the vector:
		// the argument's byte becomes the vector's allocator at +0x10, the three pointers at
		// +0x14 to +0x1c are cleared.
		tScrapShipsResponse( int32 param_1 );

		virtual void StreamOut( nDataStore::tOutput& output ) const;
		virtual void StreamIn( nDataStore::tInput& input );

		std::vector<nDatabase::tID> field_10;
	};
}

typedef char nStoredProcedureArguments_tScrapShipsRequest_tScrapShipsResponse_size_is_0x20[ sizeof( nStoredProcedureArguments::tScrapShipsRequest::tScrapShipsResponse ) == 0x20 ? 1 : -1 ];

#endif
