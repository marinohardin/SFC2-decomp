// Unit:      unsorted/nAsyncDatabaseProcedure__tKillNews_00573737.cpp
// Functions: 0x00573737 to 0x00573737, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nAsyncDatabaseProcedure__tKillNews.h"
#include "Common/DataStore/DataStoreInput.h"
#include "unsorted/c_00546027.h"
#include "unsorted/nAsyncDatabaseProcedure__tAsyncDatabase.h"
#include "unsorted/nStoredProcedureArguments__tKillNewsRequest.h"
#include "unsorted/tNewsStory.h"
#include <vector>

// Defined in unsorted/fn_00573220.cpp.
template<> std::vector< tNewsStory >::~vector();

// HYPOTHESIS: a count of the stories removed; only this function's increment is known.
extern int g_00c38734;

namespace nAsyncDatabaseProcedure
{

// HYPOTHESIS: the callback for the request: reads the stories the request's time selects and
// removes each from the database.
// MATCH-ONLY: the linker folded the request's getter of its time (+0x0c) with 0x0055e60f; the
// cast reaches it under the name that address is claimed with.
// FUNCTION: STARFLEETOP 0x00573737
void tKillNews::fn_00573737( const nDataStore::tBuffer* pBuffer )
{
	nStoredProcedureArguments::tKillNewsRequest request;
	nDataStore::tInput input( pBuffer );
	input >> request;

	fn_00719050();
	std::vector< tNewsStory > stories;
	fpAsyncDatabase->vfunction23( *(const tNewsStory::tDetailTime*)( (c_00427db2&)request ).fn_0055e60f(), &stories );
	for( std::vector< tNewsStory >::iterator i = stories.begin(); i != stories.end(); ++i )
	{
		g_00c38734++;
		tNewsStory story( *i );
		fpAsyncDatabase->vfunction55( i );
	}
}

}
