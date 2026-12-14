// Unit:      unsorted/tNotifyRelayS.cpp
// Functions: 0x005ce228 to 0x005ce306, 4 in op/UNITS.tsv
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
	// +0xd0: deleted through slot 0 under the optex.
	// HYPOTHESIS: a tObject. Only the virtual destructor in slot 0 is evidence.
	tObject*	field_d0;
	// +0xd4: ended by the empty body at 0x005d80e0. The class recovery's size of 0xd4 is short
	// of this member.
	// HYPOTHESIS: the class of tMapRelayS's last member, which ends with the same shared body.
	fn_005c19a3_Object	field_d4;
};
typedef char tNotifyRelayS_size_is_0xd8[sizeof(tNotifyRelayS) == 0xd8 ? 1 : -1];

// FUNCTION: STARFLEETOP 0x005ce228
// FUNCTION: STARFLEETOP 0x005ce244
tNotifyRelayS::~tNotifyRelayS()
{
	tOptex::tGuard guard( &field_b8 );

	delete field_d0;
}

// FUNCTION: STARFLEETOP 0x005ce2c0
bool tNotifyRelayS::fn_slot3( void )
{
	tOptex::tGuard guard( &field_b8 );

	fn_005d3c14();
	guard.Leave();
	return false;
}
