#include "Meta/Servers/Economy/AsyncEconomyProcedures/tEconomyRelayS.h"
#include "unsorted/fn_005c427c_Owner.h"

inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// FUNCTION: STARFLEETOP 0x005a7c44
tEconomyRelayS::tEconomyRelayS()
	: field_d0( 0 ), field_d4( 1 )
{
	((fn_005c427c_Owner*)&field_d8)->fn_005a8373();
}

// The original enters and leaves the optex at +0xb8 (waiting for a thread still holding it),
// then ends the members at +0x144 and +0xd8 and the tRelay base.
// FUNCTION: STARFLEETOP 0x005a7cad
// FUNCTION: STARFLEETOP 0x005a7cc9
tEconomyRelayS::~tEconomyRelayS()
{
	field_b8.Enter();
	field_b8.Leave();
}

// FUNCTION: STARFLEETOP 0x005a7d33
bool tEconomyRelayS::fn_slot3( void )
{
	tOptex::tGuard guard( &field_b8 );

	fn_005d3c14();
	guard.Leave();
	return false;
}
