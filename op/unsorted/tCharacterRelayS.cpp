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

// Name from the exe's RTTI (.?AVtCharacterRelayS@@).
// Base tRelay from the RTTI hierarchy; the slots are its vtable at 0x007b37b8.
class tCharacterRelayS : public tRelay
{
public:
	tCharacterRelayS();						// STARFLEETOP 0x0059a51c
	virtual ~tCharacterRelayS();			// STARFLEETOP 0x0059a59f
	// Slot 3 (0x0059a622): calls tRelay's slot 13 under the optex.
	virtual bool	fn_slot3( void );
	// Slot 4 (0x0059a668).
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
typedef char tCharacterRelayS_size_is_0xd8[sizeof(tCharacterRelayS) == 0xd8 ? 1 : -1];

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
