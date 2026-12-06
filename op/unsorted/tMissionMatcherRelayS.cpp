// Unit:      unsorted/tMissionMatcherRelayS.cpp
// Functions: 0x005861fe to 0x00586301, 5 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Switch/DataHandler.h"

// Name from the exe's RTTI (.?AVtMissionMatcherRelayS@@).
// HYPOTHESIS: derived from nSwitch::tDataHandler, perhaps indirectly: 0x005862e3 calls the
// virtual at +0x1c on its own object and releases the result through a tRefCount at +0xc, as
// tDataHandler's slot 7 returns it.
class tMissionMatcherRelayS : public nSwitch::tDataHandler
{
public:
	// HYPOTHESIS: a member of this class by its place between the class's virtuals.
	void fn_005862e3();

	// 0x0058629d, in the place of tDataHandler's slot 3.
	virtual bool	fn_slot3( void );
	// HYPOTHESIS: the table at 0x007b30f0 has three slots after the base's destructor; 0x0058629d
	// calls the last, at +0x34. Their signatures are not recovered.
	virtual void	fn_slot11( void );
	virtual void	fn_slot12( void );
	virtual void	fn_slot13( void );

protected:
	// +0xb4: not recovered.
	int32u			f_b4;
	// +0xb8: the optex slot 3 holds around its call.
	tOptex			f_b8;
};

// Inline in the SDK; Optex.h declares it only.
inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// FUNCTION: STARFLEETOP 0x0058629d
bool tMissionMatcherRelayS::fn_slot3( void )
{
	tOptex::tGuard guard( &f_b8 );

	fn_slot13();
	guard.Leave();
	return false;
}

// FUNCTION: STARFLEETOP 0x005862e3
void tMissionMatcherRelayS::fn_005862e3()
{
	fn_slot7();
}
