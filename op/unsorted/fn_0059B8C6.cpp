// Unit:      unsorted/fn_0059B8C6.cpp
// Functions: 0x0059b8c6 to 0x0059b90e, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_005c427c_Owner.h"
#include "Common/Settings.h"
#include "unsorted/tCharacterSettings.h"

// The server settings accessor used in fn_0058F952.cpp.
tSettings* fn_005d481f();

inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// FUNCTION: STARFLEETOP 0x0059b8c6
void fn_005c427c_Owner::fn_0059b8c6()
{
	tOptex::tGuard guard( &m04 );

	FUN_005c427c();
	fn_0059b90e();
	guard.Leave();
}

// HYPOTHESIS: the receiver is tCharacterSettings. The numeric list uses
// the folded vector storage at +0x154, followed by the string list.
// FUNCTION: STARFLEETOP 0x0059b90e
void fn_005c427c_Owner::fn_0059b90e()
{
	tOptex::tGuard guard( &m04 );
	tCharacterSettings* settings = (tCharacterSettings*)this;
	tSettings* server = fn_005d481f();

	server->GetValue( "Character/General/TurnFrequency", &settings->field_18 );
	server->GetValue( "Character/General/PlayersMax", &settings->field_1c[0] );
	server->GetValue( "Character/General/PlayersLoggedOnMax", &settings->field_1c[1] );
	server->GetList( "Character/Create/Federation", &settings->field_28, NULL );
	server->GetList( "Character/Create/Klingon", &settings->field_38, NULL );
	server->GetList( "Character/Create/Romulan", &settings->field_48, NULL );
	server->GetList( "Character/Create/Lyran", &settings->field_58, NULL );
	server->GetList( "Character/Create/Hydran", &settings->field_68, NULL );
	server->GetList( "Character/Create/Gorn", &settings->field_78, NULL );
	server->GetList( "Character/Create/ISC", &settings->field_88, NULL );
	server->GetList( "Character/Create/Mirak", &settings->field_98, NULL );
	server->GetList( "Character/Create/Orion", &settings->field_a8, NULL );
	server->GetList( "Character/Create/OrionOrion", &settings->field_c8, NULL );
	server->GetList( "Character/Create/OrionKorgath", &settings->field_d8, NULL );
	server->GetList( "Character/Create/OrionPrime", &settings->field_e8, NULL );
	server->GetList( "Character/Create/OrionTigerHeart", &settings->field_f8, NULL );
	server->GetList( "Character/Create/OrionBeastRaiders", &settings->field_108, NULL );
	server->GetList( "Character/Create/OrionSyndicate", &settings->field_118, NULL );
	server->GetList( "Character/Create/OrionWyldeFire", &settings->field_128, NULL );
	server->GetList( "Character/Create/OrionCamboro", &settings->field_138, NULL );
	server->GetList( "Character/Create/Monster", &settings->field_b8, NULL );
	server->GetValue( "Ship/StartingShip/Misc/MinBPV", &settings->field_148 );
	server->GetValue( "Ship/StartingShip/Misc/MaxBPV", &settings->field_14c );
	server->GetValue( "Ship/StartingShip/Misc/EmpireEconomicBonus", &settings->field_150 );
	server->GetList( "Ship/StartingShip/EmpireDeltas",
		(std::vector<long>*)&settings->field_154, &settings->field_164 );
	server->GetValue( "Score/Rank/LieutenantCommander", &settings->field_174 );
	server->GetValue( "Ship/AssignShips/PrestigeModiferOnShipGrant", &settings->field_178 );
	guard.Leave();
}
