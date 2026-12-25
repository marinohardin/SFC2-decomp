// Unit:      unsorted/fn_00560784.cpp
// Functions: 0x00560784 to 0x00560784, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBCharacterProc/AsyncDatabaseProcedure_ClearPreparedMissionsID.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Switch/Switch.h"
#include "Tiger/tstring.h"
#include "unsorted/fn_005430ad_owner.h"
#include "unsorted/nAsyncDatabaseProcedure__tAsyncDatabase.h"
#include "unsorted/nStoredProcedureArguments__tClearPreparedMissionsIDRequest.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"
#include "unsorted/tServCharacter.h"

#include <locale>

// MATCH-ONLY: the request's getter of the byte at +0x0c (0x007168e0) is folded with a protected
// member of the library's numpunct, the name the symbol table has. The library's class defines it
// inline, so only as much of the class is declared here as the call needs; the class derived from
// it only reaches the protected member.
namespace std
{
template<> class numpunct<char>
{
protected:
	virtual char do_decimal_point() const;
};
}

class fn_007168e0_access : public std::numpunct<char>
{
public:
	typedef std::numpunct<char> base;
	char fn_007168e0() const
	{
		return this->base::do_decimal_point();
	}
};

using namespace nAsyncDatabaseProcedure;

// HYPOTHESIS: the callback for the request: reads the one character asked for, clears its
// prepared missions' identifier and writes it back; when the request wants an answer, sends the
// status 0, or 2 when the database did not give exactly one character.
// MATCH-ONLY: the linker folded three getters this calls with others of the same code; the casts
// reach them under the names the symbol table has: the request's identifier (+0x18, 0x0055e877),
// its flag (+0x0c, 0x007168e0) and its vfunction9 (+0x14, 0x00716950).
// FUNCTION: STARFLEETOP 0x00560784
void tClearPreparedMissionsID::fn_00560784( const nDataStore::tBuffer* pBuffer )
{
	nDataStore::tInput input( pBuffer );
	nStoredProcedureArguments::tClearPreparedMissionsIDRequest request;
	input >> request;

	fn_00719050();
	std::vector<tServCharacter> characters;
	std::vector<nDatabase::tID> characterIDs;
	characterIDs.push_back( (const nDatabase::tID&)( (nStoredProcedureArguments::tGetCharactersRequest&)request ).fn_0055e877() );
	fpAsyncDatabase->vfunction3( characterIDs, &characters, 0 );
	std::vector<tServCharacter>::iterator character = characters.begin();
	if( characters.size() == 1 )
	{
		( (fn_005430ad_owner*)character )->fn_00543ac3( nDatabase::tID() );
		fpAsyncDatabase->vfunction42( *character );
	}
	if( ( (fn_007168e0_access&)request ).fn_007168e0() )
	{
		nStoredProcedureArguments::tClearPreparedMissionsIDRequest::tClearPreparedMissionsIDResponse response;
		if( characters.size() != 1 )
			response.fn_00716310( 2 );
		else
			response.fn_00716310( 0 );
		field_1c->fn_00714020( request.vfunction8().Get(), ( (tString&)request ).mStrLen(), &response );
	}
}
