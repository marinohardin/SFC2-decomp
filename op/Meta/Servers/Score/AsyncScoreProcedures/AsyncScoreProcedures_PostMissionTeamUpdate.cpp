// Unit:      Meta/Servers/Score/AsyncScoreProcedures/AsyncScoreProcedures_PostMissionTeamUpdate.cpp
// Functions: 0x005a0383 to 0x005a07b7, 5 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   game-release (harness/units.json)

#define DATABASEID_OUT_OF_LINE_COPY	// MATCH-ONLY: 0x005a0383 calls the ID's copy constructor (0x00564909)

#include <string>
#include <vector>

#include "Common/Exceptions/Validate.h"
#include "Common/Settings.h"
#include "Common/Thread/ThreadPool.h"
#include "Switch/Switch.h"
#include "unsorted/c_00546027.h"
#include "unsorted/c_00546337.h"
#include "unsorted/c_005cf073_Object.h"
#include "unsorted/fn_005d2a41_Object.h"
#include "unsorted/nAsyncScoreProcedures__tPostMissionTeamUpdate.h"
#include "unsorted/nStoredProcedureArguments__tKillShipsRequest.h"
#include "unsorted/nStoredProcedureArguments__tRequestAssignShip.h"
#include "unsorted/nStoredProcedureArguments__tRequestPlaceBase.h"
#include "unsorted/tAddressMgr.h"
#include "unsorted/tNotifierAgent.h"
#include "unsorted/tObject_005d27f1.h"
#include "unsorted/tShip.h"

// MATCH-ONLY: declared only, so that the destructor is called out of line (0x0053d691).
template<> std::vector< nDatabase::tID >::~vector();
namespace std { template<> void _Construct( nDatabase::tID* _P, const nDatabase::tID& _V ); }	// MATCH-ONLY: the copy at 0x0042c986 is called
// HYPOTHESIS: fn_005d481f returns the server settings; name not known.
tSettings* fn_005d481f();

c_005cf073_Object* fn_005b6e73();
long __stdcall fn_005b6edd( long classType );






























// The blank lines keep the check below on the original's line, 79.

// Asks the database to kill the ships in field_90 and tells the notifier about each of them.
// MATCH-ONLY: the check is validate() written out, because its text names the member
// (fDestroyedShips) that the shared header still calls field_90.
// MATCH-ONLY: tAsyncProcedure::fn_00719490 is folded with tThreadPool::GetThreadCount (0x00719490);
// the casts here and below call it under that name.
// FUNCTION: STARFLEETOP 0x005a0383
void nAsyncScoreProcedures::tPostMissionTeamUpdate::fn_005a0383()
{
	tNotifierAgent notifier;
	if( !( field_90.size() > 0 ) )
	{
		nException::tValidationFailed failed( "fDestroyedShips.size() > 0", __FILE__, __LINE__ );
		failed.ReportException();
	}

	fn_00719360( 7 );
	std::vector< nDatabase::tID > shipIDs;
	for( std::vector< tShip >::iterator it = field_90.begin(); it != field_90.end(); ++it )
	{
		shipIDs.push_back( it->GetID() );
		notifier.fn_005cba6e( it->GetID() );
	}

	nStoredProcedureArguments::tKillShipsRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 7 ), field_44, shipIDs );
	field_1c->fn_00714020( ( (tAddressMgr*)fn_005d27f1() )->fn_005d2d7e().Get(), 0xb, &request );
}

// Asks for a new ship for the character, its points scaled by the penalty in the settings.
// HYPOTHESIS: the first argument is the destroyed ship's battle point value, from the setting's
// name; the second is the ship's value 0x0054628e returns.
// FUNCTION: STARFLEETOP 0x005a04ef
void nAsyncScoreProcedures::tPostMissionTeamUpdate::fn_005a04ef( int32 battleValue, int32 value )
{
	float penalty;
	fn_005d481f()->GetValue( "Ship/AssignShips/DeathShipBPVPenalty", &penalty );
	int32u reducedValue = battleValue * penalty;

	nStoredProcedureArguments::tRequestAssignShip request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 5 ), field_44, reducedValue, battleValue, value, true );
	field_1c->fn_00714020( ( (fn_005d2a41_Object*)fn_005d27f1() )->fn_005d2bdc().Get(), 8, &request );
}

// Sends the request to place a base for each of the ships that is one.
// MATCH-ONLY: the original calls 0x005b6edd as a member of the object 0x005b6e73 returns (it sets
// ecx), but it is claimed as a free __stdcall function; the union calls it under that name. The
// cast calls 0x00546264 on the class it is claimed on.
// FUNCTION: STARFLEETOP 0x005a05e4
void nAsyncScoreProcedures::tPostMissionTeamUpdate::fn_005a05e4( std::vector<tShip>& ships )
{
	union
	{
		long (__stdcall* function)( long );
		long (c_005cf073_Object::*member)( long );
	} classFlag;
	classFlag.function = fn_005b6edd;
	for( std::vector< tShip >::iterator it = ships.begin(); it != ships.end(); ++it )
	{
		if( (int8u)( (c_00546027*)it )->fn_00546264() )
		{
			nStoredProcedureArguments::tRequestPlaceBase request( field_44, it->GetID(), ( fn_005b6e73()->*classFlag.member )( it->fn_00546292() ) );
			field_1c->fn_00714020( ( (fn_005d2a41_Object*)fn_005d27f1() )->fn_005d30c2().Get(), 4, &request );
		}
	}
}






















// Repairs each of the ships that is a base, by the ratio and the minimum in the settings.
// MATCH-ONLY: the check is validate() written out: its text shows that the original's parameter was
// a pointer, and the callers here pass a reference.
// FUNCTION: STARFLEETOP 0x005a069d
void nAsyncScoreProcedures::tPostMissionTeamUpdate::fn_005a069d( std::vector<tShip>& damagedShips )
{
	if( !&damagedShips )
	{
		nException::tValidationFailed failed( "damagedShips", __FILE__, __LINE__ );
		failed.ReportException();
	}

	float ratio;
	fn_005d481f()->GetValue( "Score/Base/PostBattleRepairRatio", &ratio );
	long minimum;
	fn_005d481f()->GetValue( "Score/Base/PostBattleMinimumRepair", &minimum );
	char minimumRepair = minimum;

	for( std::vector< tShip >::iterator it = damagedShips.begin(); it != damagedShips.end(); ++it )
	{
		if( (int8u)( (c_00546027*)it )->fn_00546264() )
			( (c_00546337*)it )->fn_005463cb( ratio, minimumRepair );
	}
}




// Resupplies each of the ships that is a base, by the ratio and the minimum in the settings.
// MATCH-ONLY: the check is written out as in 0x005a069d.
// FUNCTION: STARFLEETOP 0x005a07b7
void nAsyncScoreProcedures::tPostMissionTeamUpdate::fn_005a07b7( std::vector<tShip>& damagedShips )
{
	if( !&damagedShips )
	{
		nException::tValidationFailed failed( "damagedShips", __FILE__, __LINE__ );
		failed.ReportException();
	}

	float ratio;
	fn_005d481f()->GetValue( "Score/Base/PostBattleResupplyRatio", &ratio );
	long minimum;
	fn_005d481f()->GetValue( "Score/Base/PostBattleMinimumResupply", &minimum );

	for( std::vector< tShip >::iterator it = damagedShips.begin(); it != damagedShips.end(); ++it )
	{
		if( (int8u)( (c_00546027*)it )->fn_00546264() )
			( (c_00546027*)it )->fn_005465d5( ratio, minimum );
	}
}
