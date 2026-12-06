// Unit:      unsorted/tShipRelayS.cpp
// Functions: 0x0058da61 to 0x0058dbe6, 6 in op/UNITS.tsv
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

// Name from the exe's RTTI (.?AVtShipRelayS@@).
// HYPOTHESIS: derived from nSwitch::tDataHandler, perhaps indirectly: the table at 0x007b3344 has
// four slots more than the base's eleven, and the guarded member sits past the base's 0xb4 bytes.
// The type of what lies at +0x160 is not known; int is a stand-in for it.
class tShipRelayS : public nSwitch::tDataHandler
{
public:
	// HYPOTHESIS: a member of this class by its place between the class's virtuals.
	int& fn_0058dbc3();

	// 0x0058db7d, in the place of tDataHandler's slot 3.
	virtual bool	fn_slot3( void );
	// HYPOTHESIS: 0x0058db7d calls the slot at +0x34; the signatures of these are not recovered.
	virtual void	fn_slot11( void );
	virtual void	fn_slot12( void );
	virtual void	fn_slot13( void );

	// +0xb4: not recovered.
	int32u	f_b4;
	tOptex	m_b8;
	char	padcc[0x160 - 0xb8 - sizeof(tOptex)];
	int		m_160;
};

// FUNCTION: STARFLEETOP 0x0058db7d
bool tShipRelayS::fn_slot3( void )
{
	tOptex::tGuard guard( &m_b8 );

	fn_slot13();
	guard.Leave();
	return false;
}

// FUNCTION: STARFLEETOP 0x0058dbc3
int& tShipRelayS::fn_0058dbc3()
{
	tOptex::tGuard guard( &m_b8 );
	return m_160;
}
