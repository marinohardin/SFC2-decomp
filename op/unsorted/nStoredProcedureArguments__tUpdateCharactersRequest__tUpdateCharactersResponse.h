//	nStoredProcedureArguments__tUpdateCharactersRequest__tUpdateCharactersResponse.h
//
//	The response to the request that writes characters back.
//
#if !defined( nStoredProcedureArguments__tUpdateCharactersRequest__tUpdateCharactersResponse_h )
#define nStoredProcedureArguments__tUpdateCharactersRequest__tUpdateCharactersResponse_h

#include <vector>

#include "Common/Database/DatabaseID.h"
#include "unsorted/fn_0054340c_owner.h"
#include "unsorted/nStoredProcedureArguments__tUpdateCharactersRequest.h"
#include "unsorted/nSwitch__tResponse.h"

// HYPOTHESIS: the members are vectors, as the constructor builds them; the element types are
// those the stream functions read them as.
namespace nStoredProcedureArguments { class tUpdateCharactersRequest::tUpdateCharactersResponse : public nSwitch::tResponse
	{
	public:
		tUpdateCharactersResponse( int32 param_1 );
		void fn_005539d8( nDataStore::tOutput& output ) const;
		void fn_00553a03( nDataStore::tInput& input );

		std::vector< nDatabase::tID > field_10;
		std::vector< fn_0054340c_owner > field_20;
	};
}

#endif
