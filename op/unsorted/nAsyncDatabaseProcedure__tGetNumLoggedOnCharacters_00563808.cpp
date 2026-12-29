// Unit:      unsorted/nAsyncDatabaseProcedure__tGetNumLoggedOnCharacters_00563808.cpp
// Functions: 0x00563808 to 0x00563808, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <vector>

#include "unsorted/nAsyncDatabaseProcedure__tGetNumLoggedOnCharacters.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Switch/Switch.h"
#include "Tiger/tstring.h"
#include "unsorted/nAsyncDatabaseProcedure__tAsyncDatabase.h"
#include "unsorted/nStoredProcedureArguments__tGetNumLoggedOnCharactersRequest__tGetNumLoggedOnCharactersRequestResponse.h"
#include "unsorted/tServCharacter.h"

// Defined in unsorted/fn_00554EF9.cpp (0x00554ef9).
unsigned char __fastcall fn_00554ef9( const unsigned char* request );

namespace nAsyncDatabaseProcedure
{

// HYPOTHESIS: the callback for the request: reads the characters logged on and answers with their
// number; when the request's flag is set, only those whose flag 0x0054340c is set count.
// MATCH-ONLY: the linker folded two getters this calls with others of the same code: the request's
// flag (+0x18) is read by the name 0x00554ef9 is claimed under, and the cast reaches the request's
// vfunction9 (+0x14) under the name the symbol table has (0x00716950).
// FUNCTION: STARFLEETOP 0x00563808
void tGetNumLoggedOnCharacters::fn_00563808( const nDataStore::tBuffer* pBuffer )
{
	nStoredProcedureArguments::tGetNumLoggedOnCharactersRequest request;
	nDataStore::tInput input( pBuffer );
	input >> request;

	std::vector<nDatabase::tID> characterIDs;
	std::vector<tServCharacter> characters;
	fpAsyncDatabase->vfunction5( characterIDs, &characters, 1 );

	int32 count = characters.size();
	if( fn_00554ef9( (const unsigned char*)&request ) )
	{
		count = 0;
		for( std::vector<tServCharacter>::iterator it = characters.begin(); it != characters.end(); ++it )
		{
			if( it->fn_0054340c() )
				count++;
		}
	}

	// HYPOTHESIS: the response's constructor is given the request's address; its parameter is
	// declared as a number.
	nStoredProcedureArguments::tGetNumLoggedOnCharactersRequest::tGetNumLoggedOnCharactersRequestResponse response( (int32)&request, count );
	response.fn_00716310( 0 );

	fn_00719050();
	field_1c->fn_00714020( request.vfunction8().Get(), ( (tString&)request ).mStrLen(), &response );
}

}
