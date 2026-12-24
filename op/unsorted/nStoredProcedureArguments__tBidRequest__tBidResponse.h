//	nStoredProcedureArguments__tBidRequest__tBidResponse.h
//
//	Name from the exe's RTTI (.?AVtBidResponse@tBidRequest@nStoredProcedureArguments@@), vtable
//	0x007b1984: the deleting destructor 0x00556000, then StreamOut 0x005561a7 and StreamIn
//	0x005561f8 in tStreamable's two stream slots. The request forward-declares it
//	(unsorted/nStoredProcedureArguments__tBidRequest.h); its functions are in
//	unsorted/nStoredProcedureArguments__tBidRequest__tBidResponse.cpp.
//
#if !defined( nStoredProcedureArguments__tBidRequest__tBidResponse_h )
#define nStoredProcedureArguments__tBidRequest__tBidResponse_h

#include "Common/Database/DatabaseID.h"
#include "unsorted/nStoredProcedureArguments__tBidRequest.h"
#include "unsorted/nSwitch__tResponse.h"
#include "unsorted/tAuctionItem.h"

// Defined by its qualified name: the request declares it nested.
// Layout from the default constructor 0x00555faa, which constructs the tResponse base, a
// tAuctionItem at +0x10 (tAuctionItem::tAuctionItem, 0x00544b5c) and a tID at +0xb8, then
// clears +0xc8 and +0xcc; the destructor 0x0055601c destroys the same three in reverse.
// StreamOut 0x005561a7 writes the item (through its tStreamable base, +0x18), the ID and the
// two longs; StreamIn 0x005561f8 reads them with the long& operator>> (0x00535998).
class nStoredProcedureArguments::tBidRequest::tBidResponse : public nSwitch::tResponse
	{
	public:
		tBidResponse();
		tBidResponse* scalar_deleting_destructor( unsigned char flags );
		// HYPOTHESIS: 0x00556063 takes the item by pointer (copied into +0x10 through the
		// item's assignment, 0x005560f7, when it is not null), the ID by value (destroyed by
		// the callee), and the two longs for +0xc8 and +0xcc. The first argument is read as
		// the one nSwitch::tResponse's constructor takes; the names are not known.
		tBidResponse( int32 param_1, const tAuctionItem* item, nDatabase::tID id, int32 param_4, int32 param_5 );
		// The destructor 0x0055601c stores no vtable pointer, as only VC6's implicit
		// destructor does, so the class declares none.

		virtual	void StreamOut( nDataStore::tOutput& output ) const;
		virtual	void StreamIn( nDataStore::tInput& input );

		tAuctionItem field_10;
		nDatabase::tID field_b8;
		int32 field_c8;
		int32 field_cc;
	};

// HYPOTHESIS: 0xd0, the end of the last member the constructors write; no allocation confirms it.
typedef char nStoredProcedureArguments_tBidRequest_tBidResponse_size_is_0xd0[ sizeof( nStoredProcedureArguments::tBidRequest::tBidResponse ) == 0xd0 ? 1 : -1 ];

#endif
