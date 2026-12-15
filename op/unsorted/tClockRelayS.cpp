// Unit:      unsorted/tClockRelayS.cpp
// Functions: 0x005c662f to 0x005c6888, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tMapRelayS.h"
#include "unsorted/fn_005c799e_Object.h"
#include "unsorted/tCurrentTime.h"
#include "unsorted/nSwitch__tAddress.h"

inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// HYPOTHESIS: the member at tClockRelayS +0x130, a pointer at +0 guarded by the lock at +4.
// fn_005c75f8 takes the lock, ends and deletes the pointee and clears the pointer; the
// destructor, inlined into tClockRelayS's, calls it and then ends the lock. The class, its
// pointee's type and its size beyond the lock are not recovered.
class fn_005c75f8_Object
{
public:
	~fn_005c75f8_Object();
	void fn_005c75f8();

	void*	field_00;
	tOptex	field_04;
};

inline fn_005c75f8_Object::~fn_005c75f8_Object()
{
	fn_005c75f8();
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
	// The members and their order are the destructor's (0x005c664b), last destroyed first.
	// +0xd0: released through the tRefCount at +0xc of the pointee, as tMapRelayS's +0xd8.
	tSmartPtr<nSwitch::tAddress>	field_d0;
	// +0xd4, +0xd8: deleted through slot 0 under the optex.
	// HYPOTHESIS: tObjects. Only the virtual destructor in slot 0 is evidence.
	tObject*	field_d4;
	tObject*	field_d8;
	fn_005c799e_Object	field_dc;
	// +0x100: ended by ~tStreamable alone, 0x30 bytes.
	// HYPOTHESIS: the clock's current time.
	tCurrentTime	field_100;
	fn_005c75f8_Object	field_130;
	// +0x148: ended by the empty body at 0x005d80e0.
	// HYPOTHESIS: the class of tMapRelayS's last member, which ends with the same shared body.
	fn_005c19a3_Object	field_148;
	// +0x14c: ended by the inlined basic_string::_Tidy( true ).
	std::string	field_14c;
	// +0x15c: not recovered; the destructor does not touch it.
	int32u	field_15c;
	int32u	field_160;
	nSwitch::tAddress	field_164;
};

// FUNCTION: STARFLEETOP 0x005c662f
// FUNCTION: STARFLEETOP 0x005c664b
tClockRelayS::~tClockRelayS()
{
	tOptex::tGuard guard( &field_b8 );

	if( field_d4 )
	{
		delete field_d4;
		field_d4 = NULL;
	}
	if( field_d8 )
	{
		delete field_d8;
		field_d8 = NULL;
	}
}

// FUNCTION: STARFLEETOP 0x005c6888
bool tClockRelayS::fn_slot3( void )
{
	tOptex::tGuard guard( &field_b8 );

	fn_005d3c14();
	guard.Leave();
	return false;
}
