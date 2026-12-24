// Unit:      unsorted/tCharacterRelayS.cpp
// Functions: 0x0059a51c to 0x0059a668, 5 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tMapRelayS.h"

inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

#include "unsorted/tCharacterRelayS.h"






















// FUNCTION: STARFLEETOP 0x0059a583
// FUNCTION: STARFLEETOP 0x0059a59f
tCharacterRelayS::~tCharacterRelayS()
{
	tOptex::tGuard guard( &field_b8 );

	if( field_d0 )
	{
		delete field_d0;
		field_d0 = NULL;
	}
}

// FUNCTION: STARFLEETOP 0x0059a622
bool tCharacterRelayS::fn_slot3( void )
{
	tOptex::tGuard guard( &field_b8 );

	fn_005d3c14();
	guard.Leave();
	return false;
}
