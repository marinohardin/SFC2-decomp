//	nStoredProcedureArguments__tBidRequest__tBidResponse.h
//
//	Name from the exe's RTTI (.?AVtBidResponse@tBidRequest@nStoredProcedureArguments@@), whose
//	base is nSwitch::tResponse (both constructors call 0x00716230, the destructor 0x00716270).
//	Vftable 0x007b1984: the scalar deleting destructor 0x00556000, StreamOut 0x005561a7 and
//	StreamIn 0x005561f8. Constructors 0x00555faa and 0x00556063, destructor 0x0055601c.
//
#if !defined( nStoredProcedureArguments__tBidRequest__tBidResponse_h )
#define nStoredProcedureArguments__tBidRequest__tBidResponse_h

#include "Common/BaseTypes.h"
#include "Common/Database/DatabaseID.h"
#include "unsorted/nSwitch__tResponse.h"
#include "unsorted/nStoredProcedureArguments__tBidRequest.h"
#include "unsorted/tAuctionItem.h"

// The destructor is implicit: 0x0055601c stores no vtable pointer before it destroys the tID at
// +0xb8 (0x006fa430), the tAuctionItem at +0x10 (0x00544c24) and the base. A unit that emits it
// claims it by its decorated symbol.
namespace nStoredProcedureArguments { class tBidRequest::tBidResponse : public nSwitch::tResponse
	{
	public:
		// 0x00555faa: tResponse's constructor with 0, the tAuctionItem and tID default
		// constructors (0x00544b5c, 0x006fa3f0), then +0xc8 and +0xcc cleared.
		tBidResponse();
		// 0x00556063 (ret 0x20): the first argument goes to tResponse's constructor; the tID is
		// passed by value and copied into +0xb8; the two dwords go to +0xc8 and +0xcc; then, when
		// the pointer is not null, the item is assigned to +0x10 through tAuctionItem's
		// operator= (0x005560f7, the implicit one: it starts with tDatabaseObject's operator=).
		// HYPOTHESIS: the names and signedness of the arguments.
		tBidResponse( int32 param_1, const tAuctionItem* item, nDatabase::tID id, long param_4, long param_5 );

		// 0x005561a7: tResponse's StreamOut (0x00725bf0), then +0x10 and +0xb8 through the
		// tStreamable operator and +0xc8 and +0xcc through operator<<( int32u ) (0x00535919).
		// 0x005561f8 reads them back after tResponse's slot 2 (0x00716280), the dwords through
		// operator>>( long& ) (0x00535998).
		virtual	void StreamOut( nDataStore::tOutput& output ) const;
		virtual	void StreamIn( nDataStore::tInput& input );

	protected:
		tAuctionItem field_10;
		nDatabase::tID field_b8;
		// HYPOTHESIS: signedness and meaning.
		long field_c8;
		long field_cc;
	};
}

typedef char nStoredProcedureArguments_tBidRequest_tBidResponse_size_is_0xd0[ sizeof( nStoredProcedureArguments::tBidRequest::tBidResponse ) == 0xd0 ? 1 : -1 ];

#endif
