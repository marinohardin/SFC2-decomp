//	nStoredProcedureArguments__tGetNotifies__tGetNotifiesResponse.h
//
//	Names from the exe's RTTI: the request (.?AVtGetNotifies@nStoredProcedureArguments@@, base
//	nSwitch::tRequestWithResponse, vftable 0x007b1dd4, constructor 0x0055eadd, destructor
//	0x0055eb0b) and its nested response (base nSwitch::tResponse, vftable 0x007b1dc4,
//	constructor 0x0055ea61, destructor 0x0055ea2c). The request is declared nowhere else, so
//	it is declared here with its nested class.
//
#if !defined( nStoredProcedureArguments__tGetNotifies__tGetNotifiesResponse_h )
#define nStoredProcedureArguments__tGetNotifies__tGetNotifiesResponse_h

#include "unsorted/nSwitch__tRequestWithResponse.h"
#include "unsorted/nSwitch__tResponse.h"

// The request's stream slots are 0x0055f8b1 and 0x0055f8bd, shared with tCauseTurnBreak
// and tMoveAIRequest: the base's only, so it has no member of its own.


void __fastcall dc_DestroyNotifies( void* object );

struct fn_0055eb81_Allocator {};

// HYPOTHESIS: a container that 0x0055eb81 destroys, laid out as a VC6 std::vector<tNotify>
// (unsorted/fn_0055EB16.cpp); 0x00572e56 builds an empty one in place, copying the allocator.
struct fn_0055eb81_Member
{
	fn_0055eb81_Allocator field_00;
	void* field_04;
	void* field_08;
	void* field_0c;
	~fn_0055eb81_Member() { dc_DestroyNotifies( this ); }
	fn_0055eb81_Member( const fn_0055eb81_Allocator& allocator = fn_0055eb81_Allocator() ) :
		field_00( allocator ), field_04( 0 ), field_08( 0 ), field_0c( 0 ) {}
	// HYPOTHESIS: the copy constructor at 0x0055eb16.
	fn_0055eb81_Member( const fn_0055eb81_Member& other );
};

namespace nStoredProcedureArguments { class tGetNotifies : public nSwitch::tRequestWithResponse
	{

	public:
		class tGetNotifiesResponse;

		tGetNotifies();
		virtual ~tGetNotifies();

		virtual	void StreamOut( nDataStore::tOutput& output ) const;
		virtual	void StreamIn( nDataStore::tInput& input );
	};

}

namespace nStoredProcedureArguments { class tGetNotifies::tGetNotifiesResponse : public nSwitch::tResponse
	{
	public:
		tGetNotifiesResponse();
		// 0x0055ea61 copies the container into +0x10.
		tGetNotifiesResponse( const fn_0055eb81_Member& value );
		// The destructor is implicit: 0x0055ea2c stores no vtable pointer.

		// 0x0055ea9f: the member at +0x10 through 0x0055ebb9; 0x0055eabe: tResponse's
		// slot 2 (0x00716280), then the member through 0x0055ec2e.
		virtual	void StreamOut( nDataStore::tOutput& output ) const;
		virtual	void StreamIn( nDataStore::tInput& input );

	protected:
		// HYPOTHESIS: a 0x10-byte container (the size of a std::vector); its element type
		// is not recovered.
		fn_0055eb81_Member field_10;
	};
}

typedef char nStoredProcedureArguments_tGetNotifies_size_is_0x18[ sizeof( nStoredProcedureArguments::tGetNotifies ) == 0x18 ? 1 : -1 ];
// HYPOTHESIS: the response's size; no member streams after +0x10.
typedef char nStoredProcedureArguments_tGetNotifiesResponse_size_is_0x20[ sizeof( nStoredProcedureArguments::tGetNotifies::tGetNotifiesResponse ) == 0x20 ? 1 : -1 ];

#endif
