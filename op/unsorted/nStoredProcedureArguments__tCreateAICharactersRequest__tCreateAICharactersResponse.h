//	nStoredProcedureArguments__tCreateAICharactersRequest__tCreateAICharactersResponse.h
//
//	Names from the exe's RTTI: the request (.?AVtCreateAICharactersRequest@nStoredProcedureArguments@@,
//	base nSwitch::tRequestWithResponse, vftable 0x007b1564, constructors 0x00551dd2 and
//	0x00551e49, destructor 0x00551e14) and its nested response (base nSwitch::tResponse,
//	vftable 0x007b1554, constructor 0x00551d27, destructor 0x00551d6f). The request is
//	declared nowhere else, so it is declared here with its nested class.
//
#if !defined( nStoredProcedureArguments__tCreateAICharactersRequest__tCreateAICharactersResponse_h )
#define nStoredProcedureArguments__tCreateAICharactersRequest__tCreateAICharactersResponse_h

#include "unsorted/nSwitch__tRequestWithResponse.h"
#include "unsorted/nSwitch__tResponse.h"

namespace nStoredProcedureArguments
{

	class tCreateAICharactersRequest : public nSwitch::tRequestWithResponse
	{
	public:
		class tCreateAICharactersResponse : public nSwitch::tResponse
		{
		public:
			tCreateAICharactersResponse( int32 param_1 );
			virtual ~tCreateAICharactersResponse();

			// 0x00552cab: the member at +0x10 through 0x0053fece; 0x00551da4: tResponse's
			// slot 2 (0x00716280), then the member through 0x0053ffd7.
			virtual	void StreamOut( nDataStore::tOutput& output ) const;
			virtual	void StreamIn( nDataStore::tInput& input );

		protected:
			// 0x00551d27 stores the constructor's bool at +0x10 and zeroes three words at
			// +0x14..+0x1c (a vector's first, last and end pointers); the element type is not
			// recovered.
			int8u m_10;
			int32 m_14;
			int32 m_18;
			int32 m_1c;
		};

		// HYPOTHESIS: one of the two constructors takes no argument; the other's arguments are
		// not recovered.
		tCreateAICharactersRequest();
		virtual ~tCreateAICharactersRequest();

		// 0x00551f07: the base's StreamOut, then +0x18 through 0x005526a6; 0x00551f26: the
		// base's slot 2, then +0x18 through 0x005526ff.
		virtual	void StreamOut( nDataStore::tOutput& output ) const;
		virtual	void StreamIn( nDataStore::tInput& input );

	protected:
		// HYPOTHESIS: a 0x10-byte container; its element type is not recovered.
		int8u field_18[0x10];
	};

}

// HYPOTHESIS: both sizes; no member streams after the containers.
typedef char nStoredProcedureArguments_tCreateAICharactersRequest_size_is_0x28[ sizeof( nStoredProcedureArguments::tCreateAICharactersRequest ) == 0x28 ? 1 : -1 ];
typedef char nStoredProcedureArguments_tCreateAICharactersResponse_size_is_0x20[ sizeof( nStoredProcedureArguments::tCreateAICharactersRequest::tCreateAICharactersResponse ) == 0x20 ? 1 : -1 ];

#endif
