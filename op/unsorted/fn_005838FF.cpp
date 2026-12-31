// Unit:      unsorted/fn_005838FF.cpp
// Functions: 0x005838ff to 0x00583c9d, 4 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include <string>
#include <vector>

#include "unsorted/fn_00585bde_owner.h"

// The copy unsorted/fn_00402000.cpp defines (0x00402d42).
template<> std::vector<std::string>::~vector();

// MATCH-ONLY: the destructor restated with throw(), as unsorted/fn_00583000.cpp does: the original
// sets no unwind state before calling it. Its body is the one at 0x004296c8.
inline tOptex::~tOptex() throw()
{
	if( fUse != tThreadState::kIgnoreThreadObject )
	{
		if( fUseCriticalSections && fpSharedInfo != NULL )
			::DeleteCriticalSection( &fpSharedInfo->fCriticalSection );
		if( fEvent != NULL )
			::CloseHandle( fEvent );
		if( fFileMapping == NULL )
		{
			delete fpSharedInfo;
		}
		else
		{
			::UnmapViewOfFile( fpSharedInfo );
			::CloseHandle( fFileMapping );
		}
	}
}

// Inline in the SDK; Optex.h declares it only.
inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

tThreadState *fn_005d4c97();

#include "unsorted/fn_004bd431_Object.h"
// HYPOTHESIS: a global object that nothing else refers to; its name is not known.
// FUNCTION: STARFLEETOP 0x005838f3 _$E21
fn_004bd431_Object g_005838f3_object;

// FUNCTION: STARFLEETOP 0x005838ff
fn_00585bde_owner::fn_00585bde_owner()
	: fAccess( fn_005d4c97()->DefaultThreadObjectUse() ),
	  fValue(),
	  field_24( 0.0f ),
	  field_28( 45 ),
	  field_2c( 25 ),
	  field_30( 100 ),
	  field_34( 0 ),
	  field_38( 0 ),
	  field_3c( 0 ),
	  field_40( 0 ),
	  field_44( 0 ),
	  field_48( 0 ),
	  field_4c( 0 ),
	  field_50( 0 ),
	  field_54( 0 ),
	  field_58( 0 ),
	  field_5c( 0 ),
	  field_60( 0 ),
	  field_64( 0 ),
	  field_68( 0 ),
	  field_6c( 0 ),
	  field_70( 0 ),
	  field_74( 0 ),
	  field_78( 0.0f ),
	  field_7c( 0.0f ),
	  field_80( 0 ),
	  field_84( 0 ),
	  field_88( 0 ),
	  field_8c( 100 ),
	  field_90( 100 ),
	  field_94( 300 ),
	  field_98( 200 ),
	  field_9c( 0 ),
	  field_a0( 0 ),
	  field_a4( 5000 ),
	  field_a8( 5000 ),
	  field_ac( 100 ),
	  field_b0( 1000 ),
	  field_b4( 1000 ),
	  field_b8( 500 ),
	  field_bc( 0 ),
	  field_c0( -10000 ),
	  field_c4( -10000 ),
	  field_c8( -300 ),
	  field_cc( 0 ),
	  field_d0( 1000 ),
	  field_d4( 100 ),
	  field_d8( 1000 ),
	  field_dc( 300 ),
	  field_e0( 0 ),
	  field_e4( 1000 ),
	  field_e8( 300 ),
	  field_ec( 0 ),
	  field_f0( 1000 ),
	  field_f4( 300 ),
	  field_f8( 0 ),
	  field_100( 10000 ),
	  field_104( 0.2f ),
	  field_108( 1.0f ),
	  field_10c( 1.0f ),
	  field_110( 0.2f ),
	  field_114( 0 ),
	  field_118( 300 ),
	  field_11c( 0 ),
	  field_120( 5 ),
	  field_124( "Metaverse" ),
	  field_134( 2 ),
	  field_138( 0.0f ),
	  field_13c( 0.0f ),
	  field_140( 0.0f ),
	  field_144( 0.0f ),
	  field_148( 0 ),
	  field_14c( 1 ),
	  field_150( 15000 ),
	  field_154( 15000 ),
	  field_158( 1.0f ),
	  field_15c( 1.0f ),
	  field_160( 1.0f ),
	  field_164( 20 ),
	  field_168( 10 ),
	  field_16c( 30 ),
	  field_170( 0 ),
	  field_174( -100 ),
	  field_178( 2.0f ),
	  field_17c( 1.6f ),
	  field_180( 0.4f ),
	  field_1a4( 0 ),
	  field_1a8( 1 ),
	  field_1ac( 0 ),
	  field_1b0( 0 )
{
}

// FUNCTION: STARFLEETOP 0x00583be7
fn_00585bde_owner::~fn_00585bde_owner()
{
	fAccess.Enter();
	fAccess.Leave();
}

// FUNCTION: STARFLEETOP 0x00583c5c
void fn_00585bde_owner::fn_00583c5c()
{
	tOptex::tGuard guard( &fAccess );
	fn_00585bde();
	fn_00583c9d();
	guard.Leave();
}

#include "Common/Settings.h"

// HYPOTHESIS: fn_005d481f returns the server settings; name not known.
tSettings* fn_005d481f();

// Reads the settings whose defaults the constructor sets.
// FUNCTION: STARFLEETOP 0x00583c9d
void fn_00585bde_owner::fn_00583c9d()
{
	tOptex::tGuard guard( &fAccess );
	tSettings* settings = fn_005d481f();
	settings->GetValue( "MissionMatching/Turnbreak/TurnBreakRatio", &field_24 );
	settings->GetValue( "MissionMatching/Turnbreak/Mode", &field_134 );
	settings->GetValue( "MissionMatching/ScreenForMatch/EnemyHexBonus", &field_28 );
	settings->GetValue( "MissionMatching/ScreenForMatch/NeutralHexBonus", &field_2c );
	settings->GetValue( "MissionMatching/ScreenForMatch/BonusForNearbyForeignCharacters", &field_30 );
	settings->GetValue( "MissionMatching/ScreenForMatch/ChanceMove", &field_34 );
	settings->GetValue( "MissionMatching/ScreenForMatch/ChanceLogon", &field_38 );
	settings->GetValue( "MissionMatching/ScreenForMatch/ChanceTurnBreak", &field_3c );
	settings->GetValue( "MissionMatching/ScreenForMatch/ChanceMissionComplete", &field_40 );
	settings->GetValue( "MissionMatching/ScreenForMatch/ChanceMissionForfeit", &field_44 );
	settings->GetValue( "MissionMatching/ScreenForMatch/ChanceGoalExpired", &field_48 );
	settings->GetValue( "MissionMatching/ScreenForMatch/ChanceGoalComplete", &field_4c );
	settings->GetValue( "MissionMatching/ScreenForMatch/ChanceGoalInvalid", &field_50 );
	settings->GetValue( "MissionMatching/Environment/RadiusForMatching", &field_54 );
	settings->GetValue( "MissionMatching/MissionProfiles/Move", &field_58 );
	settings->GetValue( "MissionMatching/MissionProfiles/Logon", &field_5c );
	settings->GetValue( "MissionMatching/MissionProfiles/TurnBreak", &field_60 );
	settings->GetValue( "MissionMatching/MissionProfiles/GoalComplete", &field_64 );
	settings->GetValue( "MissionMatching/MissionProfiles/GoalExpired", &field_68 );
	settings->GetValue( "MissionMatching/MissionProfiles/GoalInvalid", &field_6c );
	settings->GetValue( "MissionMatching/MissionProfiles/MissionComplete", &field_70 );
	settings->GetValue( "MissionMatching/MissionProfiles/MissionForfeit", &field_74 );
	settings->GetValue( "MissionMatching/MissionScoring/ByMainCharacter", &field_78 );
	settings->GetValue( "MissionMatching/MissionScoring/ByOtherCharacters", &field_7c );
	settings->GetValue( "MissionMatching/MissionScoring/MonteCarloMissionSelect", &field_80 );
	settings->GetValue( "MissionMatching/MissionScoring/MaxMonteCarloTries", &field_84 );
	settings->GetValue( "MissionMatching/RelationshipScoring/MaxRelationShipScore", &field_88 );
	settings->GetValue( "MissionMatching/RelationshipScoring/PoorEnemyOfScore", &field_8c );
	settings->GetValue( "MissionMatching/RelationshipScoring/PoorAllyOfScore", &field_90 );
	settings->GetValue( "MissionMatching/RelationshipScoring/DecentWorstEnemyScore", &field_94 );
	settings->GetValue( "MissionMatching/RelationshipScoring/DecentAllyOfScore", &field_98 );
	settings->GetValue( "MissionMatching/RelationshipScoring/OrionDomesticWeight", &field_178 );
	settings->GetValue( "MissionMatching/RelationshipScoring/OrionNeutralWeight", &field_17c );
	settings->GetValue( "MissionMatching/RelationshipScoring/OrionEnemyWeight", &field_180 );
	settings->GetValue( "MissionMatching/TerrainScoring/PlanetTypeScoreForMatching", &field_a4 );
	settings->GetValue( "MissionMatching/TerrainScoring/BaseTypeScoreForMatching", &field_a8 );
	settings->GetValue( "MissionMatching/TerrainScoring/TerrainTypeScoreForMatching", &field_ac );
	settings->GetValue( "MissionMatching/PoliticsScoring/BonusForExactPoliticalMatch", &field_b0 );
	settings->GetValue( "MissionMatching/PoliticsScoring/LookingForOwnHexInOwn", &field_b4 );
	settings->GetValue( "MissionMatching/PoliticsScoring/LookingForOwnHexInAlly", &field_b8 );
	settings->GetValue( "MissionMatching/PoliticsScoring/LookingForOwnHexInNeutral", &field_bc );
	settings->GetValue( "MissionMatching/PoliticsScoring/LookingForOwnHexInEnemy", &field_c0 );
	settings->GetValue( "MissionMatching/PoliticsScoring/LookingForEnemyHexInOwn", &field_c4 );
	settings->GetValue( "MissionMatching/PoliticsScoring/LookingForEnemyHexInAlly", &field_c8 );
	settings->GetValue( "MissionMatching/PoliticsScoring/LookingForEnemyHexInNeutral", &field_cc );
	settings->GetValue( "MissionMatching/PoliticsScoring/LookingForEnemyHexInEnemy", &field_d0 );
	settings->GetValue( "MissionMatching/PoliticsScoring/LookingForAllyHexInOwn", &field_d4 );
	settings->GetValue( "MissionMatching/PoliticsScoring/LookingForAllyHexInAlly", &field_d8 );
	settings->GetValue( "MissionMatching/PoliticsScoring/LookingForAllyHexInNeutral", &field_dc );
	settings->GetValue( "MissionMatching/PoliticsScoring/LookingForAllyHexInEnemy", &field_e0 );
	settings->GetValue( "MissionMatching/FleetScoring/GoodBPVScore", &field_e4 );
	settings->GetValue( "MissionMatching/FleetScoring/TooWeakBPVScore", &field_e8 );
	settings->GetValue( "MissionMatching/FleetScoring/TooStrongBPV", &field_ec );
	settings->GetValue( "MissionMatching/FleetScoring/GoodShipCountScore", &field_f0 );
	settings->GetValue( "MissionMatching/FleetScoring/TooFewShipCountScore", &field_f4 );
	settings->GetValue( "MissionMatching/FleetScoring/TooManyShipCountScore", &field_f8 );
	settings->GetValue( "MissionMatching/FleetScoring/PlaceBaseMissionScore", &field_fc );
	settings->GetValue( "MissionMatching/FleetScoring/BaseScoreBonus", &field_100 );
	settings->GetValue( "MissionMatching/ScoringWeights/WeightMissionsLastPlayed", &field_104 );
	settings->GetValue( "MissionMatching/ScoringWeights/WeightPoliticsScore", &field_108 );
	settings->GetValue( "MissionMatching/ScoringWeights/WeightTerrainScore", &field_10c );
	settings->GetValue( "MissionMatching/ScoringWeights/WeightFleetScore", &field_110 );
	settings->GetValue( "MissionMatching/RecentlyPlayedScoring/MaxLastPlayedScore", &field_9c );
	settings->GetValue( "MissionMatching/RecentlyPlayedScoring/NumMissionsTracked", &field_a0 );
	settings->GetValue( "MissionMatching/AssignCharactersToSlots/MonteCarloSelectPlayer", &field_114 );
	settings->GetValue( "MissionMatching/AssignCharactersToSlots/MinimumScoreToAssignToSlot", &field_118 );
	settings->GetValue( "MissionMatching/MissionScoring/MaxSequenceScore", &field_11c );
	settings->GetValue( "MissionMatching/Game/GameSpeed", &field_120 );
	settings->GetValue( "MissionMatching/Game/SessionName", &field_124 );
	settings->GetValue( "MetaMap/Politics/AllyRatio", &field_138 );
	settings->GetValue( "MetaMap/Politics/NeutralRatio", &field_13c );
	settings->GetValue( "MetaMap/Politics/DistanceWeight", &field_140 );
	settings->GetValue( "MetaMap/Politics/TensionWeight", &field_144 );
	settings->GetValue( "Time/Clock/TimeStopWhenInTactical", &field_148 );
	settings->GetValue( "MissionMatching/General/TurnFrequency", &field_14c );
	settings->GetValue( "MissionMatching/SetupProtocol/ResponseWait", &field_150 );
	settings->GetValue( "MissionMatching/SetupProtocol/ReadyWait", &field_154 );
	settings->GetValue( "MissionMatching/Diff/CaptainDiff", &field_158 );
	settings->GetValue( "MissionMatching/Diff/CommodoreDiff", &field_15c );
	settings->GetValue( "MissionMatching/Diff/AdmiralDiff", &field_160 );
	settings->GetValue( "MissionMatching/MapScoring/PlanetScore", &field_164 );
	settings->GetValue( "MissionMatching/MapScoring/TerrainScore", &field_168 );
	settings->GetValue( "MissionMatching/MapScoring/BaseScore", &field_16c );
	settings->GetValue( "MissionMatching/ForfeitModifiers/ForfeitModifyVictoryLevel", &field_170 );
	settings->GetValue( "MissionMatching/ForfeitModifiers/ForfeitModifyRegularPrestige", &field_174 );
	settings->GetList( "MissionMatching/Backgrounds", &field_194, &field_184 );
	settings->GetValue( "MissionMatching/MissionProfiles/ShowMission", &field_1a4 );
	settings->GetValue( "MissionMatching/MissionProfiles/HasMustPlayMissions", &field_1a8 );
	settings->GetValue( "MissionMatching/MissionProfiles/MustPlayOnlyOnEnemyHex", &field_1ac );
	settings->GetValue( "MissionMatching/AssignCharactersToSlots/AllowHumanToHumanMatching", &field_1b0 );
	guard.Leave();
}
