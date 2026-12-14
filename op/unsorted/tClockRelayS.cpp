// Unit:      unsorted/tClockRelayS.cpp
// Functions: 0x005c662f to 0x005c6888, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tRelay.h"

inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// Name from the exe's RTTI.
// Base tRelay from the RTTI hierarchy; the slots are its vtable at 0x007b43e8.
class tClockRelayS : public tRelay
{
public:

	virtual ~tClockRelayS();				// STARFLEETOP 0x005c664b
	// Slot 4 (0x005c675d).
	virtual void	fn_slot4( void );
	// Slot 3 (0x005c6888): calls tRelay's slot 13 under the optex.
	virtual bool	fn_slot3( void );

protected:
	// HYPOTHESIS: the class recovery sizes the class 0x168; the members are not recovered.
	int8u	field_d0[0x168 - 0xd0];
};
typedef char tClockRelayS_size_is_0x168[sizeof(tClockRelayS) == 0x168 ? 1 : -1];

// FUNCTION: STARFLEETOP 0x005c6888
bool tClockRelayS::fn_slot3( void )
{
	tOptex::tGuard guard( &field_b8 );

	fn_005d3c14();
	guard.Leave();
	return false;
}
