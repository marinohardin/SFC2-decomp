// Unit:      unsorted/tNewsRelayS.cpp
// Functions: 0x005a5deb to 0x005a5ed4, 4 in op/UNITS.tsv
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

// Name from the exe's RTTI.
// HYPOTHESIS: derived from nSwitch::tDataHandler, perhaps indirectly, like tCharacterRelayS:
// 0x005a5e8e is in this class's vtable and locks a guard past the base's 0xb4 bytes.
class tNewsRelayS : public nSwitch::tDataHandler
{
public:
	// 0x005a5e8e, in the place of tDataHandler's slot 3.
	virtual bool	fn_slot3( void );
	// HYPOTHESIS: 0x005a5e8e calls a slot past the base's; the signatures of these are not recovered.
	virtual void	fn_slot11( void );
	virtual void	fn_slot12( void );
	virtual void	fn_slot13( void );

	// +0xb4: not recovered.
	int32u	f_b4;
	tOptex	m_b8;
};

// FUNCTION: STARFLEETOP 0x005a5e8e
bool tNewsRelayS::fn_slot3( void )
{
	tOptex::tGuard guard( &m_b8 );

	fn_slot13();
	guard.Leave();
	return false;
}
