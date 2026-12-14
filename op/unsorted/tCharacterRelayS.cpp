// Unit:      unsorted/tCharacterRelayS.cpp
// Functions: 0x0059a51c to 0x0059a668, 5 in op/UNITS.tsv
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
	// HYPOTHESIS: the class recovery sizes the class 0xd4; the member is not recovered.
	int32u	field_d0;
};
typedef char tCharacterRelayS_size_is_0xd4[sizeof(tCharacterRelayS) == 0xd4 ? 1 : -1];

// FUNCTION: STARFLEETOP 0x0059a622
bool tCharacterRelayS::fn_slot3( void )
{
	tOptex::tGuard guard( &field_b8 );

	fn_005d3c14();
	guard.Leave();
	return false;
}
