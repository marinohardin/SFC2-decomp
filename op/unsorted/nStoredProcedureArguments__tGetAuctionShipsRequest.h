//	nStoredProcedureArguments__tGetAuctionShipsRequest.h
//
//	Names from the exe's RTTI: the request for the ships on auction and its response. The
//	response's destructor is in
//	unsorted/nStoredProcedureArguments__tGetAuctionShipsRequest__tGetAuctionShipsResponse.cpp.
//
#if !defined( nStoredProcedureArguments__tGetAuctionShipsRequest_h )
#define nStoredProcedureArguments__tGetAuctionShipsRequest_h

#include "Common/Database/DatabaseID.h"
#include "unsorted/fn_005717f7_vector.h"
#include "unsorted/fn_00556ae8_tree.h"
#include "unsorted/nSwitch__tRequestWithResponse.h"
#include "unsorted/nSwitch__tResponse.h"

void __fastcall fn_00556ab0(void *object);

// HYPOTHESIS: a container that 0x00556ab0 destroys; its type is not known. The response's
// constructor (0x00556797) writes the byte at +0xc and leaves the rest to 0x00556bc4, as the
// constructor of a library tree does, whose size follows at +0x10.
struct fn_00556ab0_Member
{
	// HYPOTHESIS: the tree's empty allocator and comparison objects.
	struct tAllocator {};
	struct tCompare {};

	// MATCH-ONLY: the library tree's constructor, inline.
	explicit fn_00556ab0_Member( const tCompare& compare = tCompare(), bool multi = false, const tAllocator& allocator = tAllocator() )
		: field_00( allocator ), field_01( compare ), field_0c( multi )
	{
		( (fn_00556ae8_tree*)this )->fn_00556bc4();
	}
	~fn_00556ab0_Member() { fn_00556ab0( this ); }

	tAllocator field_00;
	tCompare field_01;
	void* field_04;
	void* field_08;
	bool field_0c;
	unsigned int field_10;
};

// Vftable 0x007b1a04. Layout from the constructors (0x0055686f, 0x0055691f, 0x005569ad) and the
// destructor 0x005568db, which destroys the vector at +0x2c and the ID at +0x18 before the base;
// it stores no vtable pointer, as only VC6's implicit destructor does, so the class declares
// none. The first two constructors store 1.0f at +0x28.
namespace nStoredProcedureArguments { class tGetAuctionShipsRequest : public nSwitch::tRequestWithResponse
	{
	public:
		class tGetAuctionShipsResponse;

		tGetAuctionShipsRequest();
		// HYPOTHESIS: the meaning of the arguments.
		tGetAuctionShipsRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, const nDatabase::tID& param_3 );
		tGetAuctionShipsRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, const nDatabase::tID& param_3, float param_4, const fn_005717f7_vector& param_5 );
		virtual void StreamOut( nDataStore::tOutput& output ) const;
		virtual void StreamIn( nDataStore::tInput& input );
		// MATCH-ONLY: the compiler's deleting destructor, written out as a member.
		tGetAuctionShipsRequest* scalar_deleting_destructor( unsigned char flags );

	protected:
		nDatabase::tID field_18;
		float field_28;
		fn_005717f7_vector field_2c;
	};
}

// 0x3c: the economy server's tGetAuctionShips (0x84 bytes) holds one at +0x48 as its last member.
typedef char nStoredProcedureArguments_tGetAuctionShipsRequest_size_is_0x3c[ sizeof( nStoredProcedureArguments::tGetAuctionShipsRequest ) == 0x3c ? 1 : -1 ];

// Vftable 0x007b19f4; the implicit destructor is 0x005567fc.
namespace nStoredProcedureArguments { class tGetAuctionShipsRequest::tGetAuctionShipsResponse : public nSwitch::tResponse
	{
	public:
		tGetAuctionShipsResponse();
		virtual void StreamOut( nDataStore::tOutput& output ) const;
		virtual void StreamIn( nDataStore::tInput& input );

		fn_00556ab0_Member field_10;
	};
}

// HYPOTHESIS: 0x24, from the member's size alone; no allocation confirms it.
typedef char nStoredProcedureArguments_tGetAuctionShipsRequest_tGetAuctionShipsResponse_size_is_0x24[ sizeof( nStoredProcedureArguments::tGetAuctionShipsRequest::tGetAuctionShipsResponse ) == 0x24 ? 1 : -1 ];

#endif
