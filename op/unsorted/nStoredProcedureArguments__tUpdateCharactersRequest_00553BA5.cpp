// Unit:      unsorted/nStoredProcedureArguments__tUpdateCharactersRequest_00553BA5.cpp
// Functions: 0x00553ba5 to 0x00553ba5, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nStoredProcedureArguments__tUpdateCharactersRequest.h"
#include "unsorted/fn_0054d279_owner.h"

namespace nStoredProcedureArguments
{

// FUNCTION: STARFLEETOP 0x00553ba5
void tUpdateCharactersRequest::fn_00553ba5( const std::vector<tServCharacter>& characters )
{
	for( std::vector<tServCharacter>::const_iterator i = characters.begin(); i != characters.end(); ++i )
	{
		nDatabase::tDatabaseObjectUpdate update( *i );
		// MATCH-ONLY: push_back, called as the claim of its body (0x0054d279) declares it.
		((fn_0054d279_owner*)&m_18)->fn_0054d279( (int)&update );
	}
}

}
