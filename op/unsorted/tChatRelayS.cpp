// Unit:      unsorted/tChatRelayS.cpp
// Functions: 0x005cae66 to 0x005cafe2, 4 in op/UNITS.tsv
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
// Base tRelay from the RTTI hierarchy; the vtable is at 0x007b4554.
class tChatRelayS : public tRelay
{
public:

	virtual ~tChatRelayS();					// STARFLEETOP 0x005cae82

protected:
	// +0xd0: deleted through slot 0 under the optex.
	// HYPOTHESIS: a tObject. Only the virtual destructor in slot 0 is evidence.
	tObject*	field_d0;
	// +0xd4: ended by the empty body at 0x005d80e0.
	// HYPOTHESIS: the class of tMapRelayS's last member, which ends with the same shared body.
	fn_005c19a3_Object	field_d4;
};

// FUNCTION: STARFLEETOP 0x005cae66
// FUNCTION: STARFLEETOP 0x005cae82
tChatRelayS::~tChatRelayS()
{
	tOptex::tGuard guard( &field_b8 );

	delete field_d0;
	field_d0 = NULL;
}
