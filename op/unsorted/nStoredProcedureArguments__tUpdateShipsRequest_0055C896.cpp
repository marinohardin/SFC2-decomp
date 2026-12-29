// Unit:      unsorted/nStoredProcedureArguments__tUpdateShipsRequest_0055C896.cpp
// Functions: 0x0055c896 to 0x0055c896, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <vector>

#include "unsorted/nStoredProcedureArguments__tUpdateShipsRequest.h"
#include "unsorted/fn_0054d279_owner.h"

// MATCH-ONLY: declared only, so that the destructor is called out of line (0x0054d244).
template<> std::vector<nDatabase::tDatabaseObjectUpdate>::~vector();

namespace nStoredProcedureArguments
{

// HYPOTHESIS: the argument is a vector of ships (elements of 0x434 bytes), not of updates as the
// declaration says.
// FUNCTION: STARFLEETOP 0x0055c896
void tUpdateShipsRequest::fn_0055c896( const std::vector<nDatabase::tDatabaseObjectUpdate>& updates )
{
	const std::vector<tShip>& ships = reinterpret_cast<const std::vector<tShip>&>( updates );
	for( std::vector<tShip>::const_iterator i = ships.begin(); i != ships.end(); ++i )
	{
		nDatabase::tDatabaseObjectUpdate update( *i );
		// MATCH-ONLY: push_back, called as the claim of its body (0x0054d279) declares it.
		((fn_0054d279_owner*)&m_18)->fn_0054d279( (int)&update );
	}
}

};
