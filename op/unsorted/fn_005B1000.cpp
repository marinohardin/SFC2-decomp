// Unit:      unsorted/fn_005B1000.cpp
// Functions: 0x005b113c to 0x005b1da0, 6 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <sstream>
#include <string>

#include "Common/DataStore/DataStoreInput.h"
#include "Common/Database/DatabaseID.h"
#include "unsorted/fn_005cefe0_owner.h"
#include "unsorted/nAsyncMapProcedures__tProcessBattle.h"
#include "unsorted/nStoredProcedureArguments__tRequestEmpireStatus__tRequestEmpireStatusResponse.h"
#include "unsorted/tHexPoint.h"

// 0x00404e8a, the string inserter, in unsorted/fn_00404000.cpp.
std::ostream& __cdecl fn_00404e8a( std::ostream& os, const std::string& str );
// 0x005d9901, an empire's full name, in unsorted/fn_005D913F.cpp.
std::string fn_005d9901( unsigned int param_1 );

// The callback for message 31, the status of an empire: sends a message when an empire comes close
// to winning or no longer is, or calls 0x005b25de.
// HYPOTHESIS: what the status values mean is not recovered beyond the two texts.
// MATCH-ONLY: the cast reaches the response's status (+0x10, 0x005e8f21) by the name the symbol
// table has.
// HYPOTHESIS: one difference remains. The original expands the first stream's `vbase destructor'
// (~basic_stringstream, then ~basic_ios) where VC6 calls it here (0x00401fd2), as for the second.
// FUNCTION: STARFLEETOP 0x005b113c
void nAsyncMapProcedures::tProcessBattle::fn_005b113c( const nDataStore::tBuffer* buffer )
{
	nStoredProcedureArguments::tRequestEmpireStatus::tRequestEmpireStatusResponse response;
	nDataStore::tInput input( buffer );
	input >> response;

	fn_00719050();

	switch( ( (const tHexPoint&)response ).fn_005e8f21() )
	{
	case 1:
		fn_005b25de( 8 );
		break;
	case 2:
		{
			std::stringstream message;
			fn_00404e8a( message, fn_005d9901( field_1cc ) ) << " is close to winning!";
			fn_005cefe0_owner().fn_005cef7e( message.str(), 0, 2, 0 );
			break;
		}
	case 4:
		{
			std::stringstream message;
			fn_00404e8a( message, fn_005d9901( field_1c8 ) ) << " is no longer in danger of winning.";
			fn_005cefe0_owner().fn_005cef7e( message.str(), 0, 2, 0 );
			break;
		}
	case 8:
		fn_005b25de( 2 );
		break;
	}
}
