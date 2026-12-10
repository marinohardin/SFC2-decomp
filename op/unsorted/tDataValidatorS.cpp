// Unit:      unsorted/tDataValidatorS.cpp
// Functions: 0x005a28ad to 0x005a29f8, 5 in op/UNITS.tsv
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

// Name from the exe's RTTI (.?AVtDataValidatorS@@).
// HYPOTHESIS: derived from nSwitch::tDataHandler, perhaps indirectly, like tCharacterRelayS:
// 0x005a29b2 is slot 3 of this class's vtable and locks a guard past the base's 0xb4 bytes.
class tDataValidatorS : public nSwitch::tDataHandler
{
public:
	// 0x005a29b2, in the place of tDataHandler's slot 3.
	virtual bool	fn_slot3( void );
	// HYPOTHESIS: 0x005a29b2 calls the slot at +0x34; the signatures of these are not recovered.
	virtual void	fn_slot11( void );
	virtual void	fn_slot12( void );
	virtual void	fn_slot13( void );

	// +0xb4: not recovered.
	int32u	f_b4;
	tOptex	m_b8;
};

// FUNCTION: STARFLEETOP 0x005a29b2
bool tDataValidatorS::fn_slot3( void )
{
	tOptex::tGuard guard( &m_b8 );

	fn_slot13();
	guard.Leave();
	return false;
}
