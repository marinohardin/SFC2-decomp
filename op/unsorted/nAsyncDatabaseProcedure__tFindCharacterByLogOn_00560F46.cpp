// Unit:      unsorted/nAsyncDatabaseProcedure__tFindCharacterByLogOn_00560F46.cpp
// Functions: 0x00560f46 to 0x00560f46, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nAsyncDatabaseProcedure__tFindCharacterByLogOn.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Switch/Switch.h"
#include "Tiger/tstring.h"
#include "unsorted/fn_0042a480_object.h"
#include "unsorted/fn_00555759_owner.h"
#include "unsorted/nAsyncCharacterProcedures__tLogOnCharacter.h"
#include "unsorted/nAsyncDatabaseProcedure__tAsyncDatabase.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"
#include "unsorted/tServCharacter.h"

namespace nAsyncDatabaseProcedure
{

// HYPOTHESIS: the callback for the request: reads the characters with the log on name of the
// request's character and answers with the one found, with the status 8 when the database does not
// give exactly one, or with 10 when the flag 0x005433dd tests is set.
// MATCH-ONLY: the linker folded two getters this calls with others of the same code; the casts
// reach them under the names the symbol table has: the request's character (+0x18, 0x0055e877) and
// the request's vfunction9 (+0x14, 0x00716950). The other casts reach functions claimed on
// stand-ins for tClientCharacter, tServCharacter and the response.
// HYPOTHESIS: the response's constructor takes the request; its parameter is declared as a number.
// FUNCTION: STARFLEETOP 0x00560f46
void tFindCharacterByLogOn::fn_00560f46( const nDataStore::tBuffer* pBuffer )
{
	nDataStore::tInput input( pBuffer );
	nStoredProcedureArguments::tCharacterRequest request;
	input >> request;

	fn_00719050();
	fn_0042a480_object& requested = (fn_0042a480_object&)( (nStoredProcedureArguments::tGetCharactersRequest&)request ).fn_0055e877();
	nStoredProcedureArguments::tCharacterRequest::tCharacterResponse response( (int32)&request );
	std::vector<tServCharacter> characters;
	fpAsyncDatabase->vfunction60( requested.FUN_0042a99a(), &characters );
	if( characters.size() != 1 )
	{
		response.fn_00716310( 8 );
	}
	else
	{
		const tServCharacter& character = characters[0];
		if( character.fn_005433dd() )
		{
			response.fn_00716310( 10 );
		}
		else
		{
			response.fn_00716310( 0 );
			( (fn_00555759_owner&)response ).fn_00555759( (const tObject_00543551*)&character );
		}
	}
	field_1c->fn_00714020( request.vfunction8().Get(), ( (tString&)request ).mStrLen(), &response );
}

}
