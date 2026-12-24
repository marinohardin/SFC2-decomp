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

// The destructor is specialized in unsorted/fn_0053F000.cpp.
template<> std::vector<tServCharacter>::~vector();

// HYPOTHESIS: the members are vectors, as the constructor builds them. The stream functions
// read the second as fn_0054340c_owner; the destructor 0x00553994 destroys it as characters.
namespace nStoredProcedureArguments { class tUpdateCharactersRequest::tUpdateCharactersResponse : public nSwitch::tResponse
	{
	public:
		tUpdateCharactersResponse( int32 param_1 );
		// MATCH-ONLY: the compiler's deleting destructor, written out as a member.
		tUpdateCharactersResponse* scalar_deleting_destructor( unsigned char flags );
		void fn_005539d8( nDataStore::tOutput& output ) const;
		void fn_00553a03( nDataStore::tInput& input );

		std::vector< nDatabase::tID > field_10;
		std::vector< tServCharacter > field_20;
	};
}

#endif
