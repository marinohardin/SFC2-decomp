// Unit:      unsorted/tInfoRelayS.cpp
// Functions: 0x005d241a to 0x005d2530, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tRelay.h"
#include "Common/Object.h"

inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// Name from the exe's RTTI.
// Base tRelay from the RTTI hierarchy; the slots are its vtable at 0x007b493c.
class tInfoRelayS : public tRelay
{
public:
	virtual ~tInfoRelayS();					// STARFLEETOP 0x005d2436
	// Slot 4 (0x005d24a0).
	virtual void	fn_slot4( void );
	// Slot 3 (0x005d2530): calls tRelay's slot 13 under the optex.
	virtual bool	fn_slot3( void );

protected:
	// +0xd0: deleted through slot 0 under the optex.
	// HYPOTHESIS: a tObject. Only the virtual destructor in slot 0 is evidence.
	tObject*	field_d0;
};
typedef char tInfoRelayS_size_is_0xd4[sizeof(tInfoRelayS) == 0xd4 ? 1 : -1];

// FUNCTION: STARFLEETOP 0x005d241a
// FUNCTION: STARFLEETOP 0x005d2436
tInfoRelayS::~tInfoRelayS()
{
	tOptex::tGuard guard( &field_b8 );

	delete field_d0;
}

// FUNCTION: STARFLEETOP 0x005d2530
bool tInfoRelayS::fn_slot3( void )
{
	tOptex::tGuard guard( &field_b8 );

	fn_005d3c14();
	guard.Leave();
	return false;
}
