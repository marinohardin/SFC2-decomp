// Unit:      unsorted/nAsyncShipProcedures__tTurnBreak_005896A0.cpp
// Functions: 0x005896a0 to 0x005897d4, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <sstream>
#include <string>
#include <vector>

#include "unsorted/nAsyncShipProcedures__tTurnBreak.h"
#include "unsorted/fn_0058d541_owner.h"
#include "unsorted/fn_0058edf6_owner.h"
#include "unsorted/fn_0058ee60_owner.h"
#include "unsorted/fn_0058eeca_owner.h"
#include "unsorted/fn_005a616c_class.h"
#include "unsorted/tFighterSpecEntry.h"
#include "unsorted/tIdiom.h"
#include "unsorted/tSpecEntry.h"

// Defined in unsorted/fn_0042D000.cpp and unsorted/nAsyncShipProcedures__tInitialize_00588205.cpp.
template<> std::basic_string<char, std::char_traits<char>, std::allocator<char> > std::basic_stringstream<char, std::char_traits<char>, std::allocator<char> >::str() const;
template<> std::vector< tSpecEntry >::~vector();
template<> std::vector< tFighterSpecEntry >::~vector();

std::ostream& __cdecl fn_00404e8a( std::ostream& os, const std::string& str );	// the string inserter (unsorted/fn_00404000.cpp)

// Reports the ships that are new this turn as news, one story for each.
// MATCH-ONLY: the casts name the relay's functions on the placeholder classes they are claimed on,
// and the entries' vector as that function takes it.
// FUNCTION: STARFLEETOP 0x005896a0
void nAsyncShipProcedures::tTurnBreak::fn_005896a0()
{
	fn_0058d541_owner* messages = (fn_0058d541_owner*)( (fn_0058eeca_owner*)field_44 )->fn_0058eeca();
	std::vector< tSpecEntry > specs;
	( (fn_0058edf6_owner*)field_44 )->fn_0058edf6( (std::vector< fn_0058caac_elem* >*)&specs );

	for( std::vector< tSpecEntry >::iterator spec = specs.begin(); spec != specs.end(); ++spec )
	{
		std::stringstream name;
		fn_00404e8a( fn_00404e8a( name, spec->fn_0055d2b3() ) << " - '", spec->fn_0059156b() ) << "'.";
		fn_005a616c_class().fn_005a61c0( messages->fn_0058d541( name.str() ), 0, 3, 3, 0 );
	}
}

// The same for the fighters.
// FUNCTION: STARFLEETOP 0x005897d4
void nAsyncShipProcedures::tTurnBreak::fn_005897d4()
{
	fn_0058d541_owner* messages = (fn_0058d541_owner*)( (fn_0058eeca_owner*)field_44 )->fn_0058eeca();
	std::vector< tFighterSpecEntry > specs;
	( (fn_0058ee60_owner*)field_44 )->fn_0058ee60( (std::vector< fn_0058cb98_elem* >*)&specs );

	for( std::vector< tFighterSpecEntry >::iterator spec = specs.begin(); spec != specs.end(); ++spec )
	{
		std::stringstream name;
		fn_00404e8a( name << "'", spec->field_10 ) << "'.";
		fn_005a616c_class().fn_005a61c0( messages->fn_0058d68d( name.str() ), 0, 3, 3, 0 );
	}
}
