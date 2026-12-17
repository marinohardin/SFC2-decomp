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
#include "unsorted/tAICharacterParameters.h"
#include "unsorted/tServCharacter.h"
#include <vector>

// The element class of the stream operators (0x0053fece, 0x0053ffd7) is declared in
// unsorted/fn_0053F000.cpp under this name; it is tServCharacter.
class fn_0054340c_owner;

namespace nDataStore
{
tInput& operator>>( tInput& input, std::vector< fn_0054340c_owner >& value );
tOutput& operator<<( tOutput& output, const std::vector< fn_0054340c_owner >& value );
}

namespace nStoredProcedureArguments
{

	class tCreateAICharactersRequest : public nSwitch::tRequestWithResponse
	{
	public:
		class tCreateAICharactersResponse : public nSwitch::tResponse
		{
		public:
			tCreateAICharactersResponse( int32 param_1 );
			// The destructor is the implicit one: 0x00551d6f stores no vftable.

			// 0x00552cab: the member at +0x10 through 0x0053fece; 0x00551da4: tResponse's
			// slot 2 (0x00716280), then the member through 0x0053ffd7.
			virtual	void StreamOut( nDataStore::tOutput& output ) const;
			virtual	void StreamIn( nDataStore::tInput& input );

		protected:
			// 0x00551d27 copies a temporary allocator byte to +0x10 and zeroes +0x14..+0x1c:
			// a default-constructed vector. 0x00551d6f destroys it through 0x0053f4ea, the
			// destructor of a vector of tServCharacter.
			std::vector< tServCharacter >	m_10;
		};

		// 0x00551e49 takes the base's two arguments and the vector by value (ret 0x18).
		tCreateAICharactersRequest();
		tCreateAICharactersRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, std::vector< tAICharacterParameters > param_3 );
		// The destructor is the implicit one: 0x00551e14 stores no vftable.

		// 0x00551f07: the base's StreamOut, then +0x18 through 0x005526a6; 0x00551f26: the
		// base's slot 2, then +0x18 through 0x005526ff.
		virtual	void StreamOut( nDataStore::tOutput& output ) const;
		virtual	void StreamIn( nDataStore::tInput& input );

		// HYPOTHESIS: the class and meaning; 0x00551ec0 takes the vector by value and passes it
		// to 0x005521f3 (taken as the vector's operator=) on the member at +0x18.
		void fn_00551ec0( std::vector< tAICharacterParameters > value );

		// HYPOTHESIS: the name and meaning; 0x00551ef4 forwards both arguments to the vector's
		// assign.
		void fn_00551ef4( const tAICharacterParameters* first, const tAICharacterParameters* last );

	protected:
		// HYPOTHESIS: the element type, from the class's place among tAICharacterParameters'
		// functions; no call in the matched code names it.
		std::vector< tAICharacterParameters > field_18;
	};

}

// HYPOTHESIS: both sizes; no member streams after the containers.
typedef char nStoredProcedureArguments_tCreateAICharactersRequest_size_is_0x28[ sizeof( nStoredProcedureArguments::tCreateAICharactersRequest ) == 0x28 ? 1 : -1 ];
typedef char nStoredProcedureArguments_tCreateAICharactersResponse_size_is_0x20[ sizeof( nStoredProcedureArguments::tCreateAICharactersRequest::tCreateAICharactersResponse ) == 0x20 ? 1 : -1 ];

#endif
