// Unit:      unsorted/tCharacterRelayS.cpp
// Functions: 0x0059a51c to 0x0059a668, 5 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Switch/DataHandler.h"

inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// Name from the exe's RTTI (.?AVtCharacterRelayS@@).
// HYPOTHESIS: derived from nSwitch::tDataHandler, perhaps indirectly, like tShipRelayS: 0x0059a622
// has the same code as that class's slot 3, with the guarded member past the base's 0xb4 bytes.
class tCharacterRelayS : public nSwitch::tDataHandler
{
public:
	// 0x0059a622, in the place of tDataHandler's slot 3.
	virtual bool	fn_slot3( void );
	// HYPOTHESIS: 0x0059a622 calls the slot at +0x34; the signatures of these are not recovered.
	virtual void	fn_slot11( void );
	virtual void	fn_slot12( void );
	virtual void	fn_slot13( void );

	// +0xb4: not recovered.
	int32u	f_b4;
	tOptex	m_b8;
};

// FUNCTION: STARFLEETOP 0x0059a622
bool tCharacterRelayS::fn_slot3( void )
{
	tOptex::tGuard guard( &m_b8 );

	fn_slot13();
	guard.Leave();
	return false;
}
