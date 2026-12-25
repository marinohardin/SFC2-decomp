// Unit:      unsorted/fn_0058F952.cpp
// Functions: 0x0058f952 to 0x0058fb4d, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Thread/Optex.h"
#include "Common/Settings.h"
#include "unsorted/fn_005c427c_Owner.h"
#include "unsorted/tShipSettings.h"

// HYPOTHESIS: fn_005d481f returns the server settings; name not known.
tSettings* fn_005d481f();

inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// HYPOTHESIS: the owner is unknown; the optex at +0x04 guards the access below.
class fn_0058fb4d_owner
{
public:
	float fn_0058fb4d();

	char	pad00[0x4];
	tOptex	m_4;
	char	pad18[0x8];
	float	m_20;
};

// FUNCTION: STARFLEETOP 0x0058f952
void fn_005c427c_Owner::fn_0058f952()
{
	tOptex::tGuard guard( &m04 );

	FUN_005c427c();
	fn_0058f99e();
}

// Reads the settings of the ship assignment.
// HYPOTHESIS: the object is a tShipSettings (0x0058d7fa calls 0x0058f952 on its member of that class);
// the claim stays on the class 0x0058f952 calls it by, and the cast names the members.
// FUNCTION: STARFLEETOP 0x0058f99e
void fn_005c427c_Owner::fn_0058f99e()
{
	tOptex::tGuard guard( &m04 );

	fn_005d481f()->GetValue( "Ship/AssignShips/EmpireEconomicBonus", &( (tShipSettings*)this )->m18 );
	fn_005d481f()->GetValue( "Ship/AssignShips/PrestigeModiferOnShipGrant", &( (tShipSettings*)this )->m1c );
	fn_005d481f()->GetValue( "Ship/AssignShips/EmpireStrengthBonusOrdinal", &( (tShipSettings*)this )->m20 );
	fn_005d481f()->GetValue( "Ship/AssignShips/MinimumClassTypeSize", &( (tShipSettings*)this )->m24 );
	fn_005d481f()->GetValue( "Ship/AssignShips/MaximumClassTypeSize", &( (tShipSettings*)this )->m28 );
	guard.Leave();
}

// FUNCTION: STARFLEETOP 0x0058fb4d
float fn_0058fb4d_owner::fn_0058fb4d()
{
	tOptex::tGuard guard( &m_4 );

	return m_20;
}
