#include "Meta/Servers/Economy/AsyncEconomyProcedures/tEconomyRelayS.h"

// HYPOTHESIS: the original destructor also destroys two members, at +0xd8 and +0x144, whose
// classes are not recovered; only the optex guard at +0xb8 is written here.
// FUNCTION: STARFLEETOP 0x005a7cad
// FUNCTION: STARFLEETOP 0x005a7cc9
tEconomyRelayS::~tEconomyRelayS()
{
	tOptex::tGuard guard( &field_b8 );
}
