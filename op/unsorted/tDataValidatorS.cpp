// Unit:      unsorted/tDataValidatorS.cpp
// Functions: 0x005a28ad to 0x005a29f8, 5 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tMapRelayS.h"

// HYPOTHESIS: the member at tDataValidatorS +0xd8. Only its destructor (0x005a359f, not yet
// written) is known; the symbol table gives it no class, and its size is not recovered.
class fn_005a359f_Object
{
public:
	~fn_005a359f_Object();
};

inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// Name from the exe's RTTI (.?AVtDataValidatorS@@).
// Base tRelay from the RTTI hierarchy; the slots are its vtable at 0x007b3970.
class tDataValidatorS : public tRelay
{
public:
	tDataValidatorS();						// STARFLEETOP 0x005a28ad
	virtual ~tDataValidatorS();				// STARFLEETOP 0x005a2948
	// Slot 3 (0x005a29b2): calls tRelay's slot 13 under the optex.
	virtual bool	fn_slot3( void );
	// Slot 4 (0x005a29f8).
	virtual void	fn_slot4( void );

protected:
	// The destructor ends members at +0xd8 and +0xd4, so the class is larger than the 0xd0 of the
	// class recovery.
	// +0xd0: not recovered.
	int32u					field_d0;
	// +0xd4: ended with the shared empty body at 0x005d80e0, as tCharacterRelayS's member is.
	// HYPOTHESIS: the class of tMapRelayS's last member.
	fn_005c19a3_Object		field_d4;
	// +0xd8: ended with 0x005a359f.
	fn_005a359f_Object		field_d8;
};

// FUNCTION: STARFLEETOP 0x005a292c
// FUNCTION: STARFLEETOP 0x005a2948
tDataValidatorS::~tDataValidatorS()
{
	field_b8.Enter();
	field_b8.Leave();
}

// FUNCTION: STARFLEETOP 0x005a29b2
bool tDataValidatorS::fn_slot3( void )
{
	tOptex::tGuard guard( &field_b8 );

	fn_005d3c14();
	guard.Leave();
	return false;
}
