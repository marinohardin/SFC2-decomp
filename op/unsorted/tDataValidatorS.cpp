// Unit:      unsorted/tDataValidatorS.cpp
// Functions: 0x005a28ad to 0x005a29f8, 5 in op/UNITS.tsv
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

	// HYPOTHESIS: the class recovery sizes the class 0xd0, tRelay's size: it adds no member.


};
typedef char tDataValidatorS_size_is_0xd0[sizeof(tDataValidatorS) == 0xd0 ? 1 : -1];

// FUNCTION: STARFLEETOP 0x005a29b2
bool tDataValidatorS::fn_slot3( void )
{
	tOptex::tGuard guard( &field_b8 );

	fn_005d3c14();
	guard.Leave();
	return false;
}
