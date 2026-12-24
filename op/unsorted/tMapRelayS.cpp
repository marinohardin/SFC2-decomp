// Unit:      unsorted/tMapRelayS.cpp
// Functions: 0x005c0ba9 to 0x005c1185, 5 in op/UNITS.tsv

#include "unsorted/tMapRelayS.h"
#include "unsorted/nSwitch__tAddress.h"

// MATCH-ONLY: inline in the SDK, as in unsorted/tClientCharacter.cpp, which claims its
// out-of-line copy (0x00429a18); the header cannot define it while that unit does.
inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// FUNCTION: STARFLEETOP 0x005c0c2e
// FUNCTION: STARFLEETOP 0x005c0c4a
tMapRelayS::~tMapRelayS()
{
	tOptex::tGuard guard( &field_b8 );
	if( m_d4 )
	{
		delete m_d4;
		m_d4 = NULL;
	}
}

// FUNCTION: STARFLEETOP 0x005c1185
bool tMapRelayS::fn_slot3( void )
{
	tOptex::tGuard guard( &field_b8 );

	fn_005d3c14();
	guard.Leave();
	return false;
}
