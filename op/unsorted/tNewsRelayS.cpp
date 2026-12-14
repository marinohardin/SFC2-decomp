// Unit:      unsorted/tNewsRelayS.cpp
// Functions: 0x005a5deb to 0x005a5ed4, 4 in op/UNITS.tsv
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
// Base tRelay from the RTTI hierarchy; the slots are its vtable at 0x007b3a9c.
class tNewsRelayS : public tRelay
{
public:

	virtual ~tNewsRelayS();					// STARFLEETOP 0x005a5e07
	// Slot 3 (0x005a5e8e): calls tRelay's slot 13 under the optex.
	virtual bool	fn_slot3( void );
	// Slot 4 (0x005a5ed4).
	virtual void	fn_slot4( void );

protected:
	// +0xd0: the destructor deletes it through slot 0 under the optex.
	// HYPOTHESIS: a tObject. Only the virtual destructor in slot 0 is evidence.
	tObject*	field_d0;
	// +0xd4: the destructor ends it with the empty body at 0x005d80e0, so the class is at least
	// 0xd8 bytes, not the 0xd4 of the class recovery.
	// HYPOTHESIS: the class of tMapRelayS's last member, which ends with the same shared body.
	fn_005c19a3_Object	field_d4;
};
typedef char tNewsRelayS_size_is_0xd8[sizeof(tNewsRelayS) == 0xd8 ? 1 : -1];

// FUNCTION: STARFLEETOP 0x005a5deb
// FUNCTION: STARFLEETOP 0x005a5e07
tNewsRelayS::~tNewsRelayS()
{
	tOptex::tGuard guard( &field_b8 );

	delete field_d0;
	field_d0 = NULL;
}

// FUNCTION: STARFLEETOP 0x005a5e8e
bool tNewsRelayS::fn_slot3( void )
{
	tOptex::tGuard guard( &field_b8 );

	fn_005d3c14();
	guard.Leave();
	return false;
}
