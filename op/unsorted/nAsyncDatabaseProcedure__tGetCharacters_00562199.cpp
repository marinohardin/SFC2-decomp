// Unit:      unsorted/nAsyncDatabaseProcedure__tGetCharacters_00562199.cpp
// Functions: 0x00562199 to 0x00562199, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <vector>

#include "unsorted/nAsyncDatabaseProcedure__tGetCharacters.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Switch/Switch.h"
#include "Tiger/tstring.h"
#include "unsorted/nAsyncDatabaseProcedure__tAsyncDatabase.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"
#include "unsorted/nStoredProcedureArguments__tGetClientCharacterRequest.h"
#include "unsorted/tServCharacter.h"

// Defined in unsorted/fn_00540000.cpp (0x005406d7).
template<> void std::vector<tServCharacter>::push_back( const tServCharacter& _X );

namespace nAsyncDatabaseProcedure
{

// HYPOTHESIS: the callback for the request: reads the characters asked for, or, when the request
// names none, those of the database's vfunction5, and answers with the ones that have a valid
// identifier. When the request's flag is set, the characters whose flag 0x0054340c is clear lose
// their identifier first. The status is 2 when the count differs from the number asked for.
// MATCH-ONLY: the linker folded two getters this calls with others of the same code; the casts
// reach them under the names the symbol table has: the response's characters (+0x10, 0x0058c2e1)
// and the request's vfunction9 (+0x14, 0x00716950).
// FUNCTION: STARFLEETOP 0x00562199
void tGetCharacters::fn_00562199( const nDataStore::tBuffer* pBuffer )
{
	nDataStore::tInput input( pBuffer );
	nStoredProcedureArguments::tGetCharactersRequest request;
	input >> request;

	fn_00719050();
	std::vector<tServCharacter> characters;
	if( request.fn_0055e877().empty() )
		fpAsyncDatabase->vfunction5( request.fn_0055e877(), &characters, 1 );
	else
		fpAsyncDatabase->vfunction3( request.fn_0055e877(), &characters, 1 );

	int count;
	if( request.fn_0055e896() )
	{
		count = 0;
		nDatabase::tID noID;
		for( std::vector<tServCharacter>::iterator it = characters.begin(); it != characters.end(); ++it )
		{
			if( !it->fn_0054340c() )
				it->SetID( noID );
			else
				count++;
		}
	}
	else
		count = characters.size();

	// HYPOTHESIS: the response's constructor is given the request's address; its parameter is
	// declared as a number.
	nStoredProcedureArguments::tGetCharactersRequest::tGetCharactersResponse response( (int32)&request );
	if( !request.fn_0055e877().empty() && request.fn_0055e877().size() != count )
		response.fn_00716310( 2 );
	else
		response.fn_00716310( 0 );
	for( std::vector<tServCharacter>::iterator it = characters.begin(); it != characters.end(); ++it )
	{
		if( it->GetID().IsValid() )
			( (std::vector<tServCharacter>*)( (nStoredProcedureArguments::tGetClientCharacterRequest::tGetClientCharacterResponse&)response ).fn_0058c2e1() )->push_back( *it );
	}
	field_1c->fn_00714020( request.vfunction8().Get(), ( (tString&)request ).mStrLen(), &response );
}

}
