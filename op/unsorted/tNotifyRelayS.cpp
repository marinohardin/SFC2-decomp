// Unit:      unsorted/tNotifyRelayS.cpp
// Functions: 0x005ce228 to 0x005ce306, 4 in op/UNITS.tsv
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
// Base tRelay from the RTTI hierarchy; the slots are its vtable at 0x007b4668.
class tNotifyRelayS : public tRelay
{
public:

	virtual ~tNotifyRelayS();				// STARFLEETOP 0x005ce244
	// Slot 3 (0x005ce2c0): calls tRelay's slot 13 under the optex.
	virtual bool	fn_slot3( void );
	// Slot 4 (0x005ce306).
	virtual void	fn_slot4( void );

protected:
	// HYPOTHESIS: the class recovery sizes the class 0xd4; the member is not recovered.
	int32u	field_d0;
};
typedef char tNotifyRelayS_size_is_0xd4[sizeof(tNotifyRelayS) == 0xd4 ? 1 : -1];

// FUNCTION: STARFLEETOP 0x005ce2c0
bool tNotifyRelayS::fn_slot3( void )
{
	tOptex::tGuard guard( &field_b8 );

	fn_005d3c14();
	guard.Leave();
	return false;
}
