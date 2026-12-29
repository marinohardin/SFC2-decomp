// Unit:      unsorted/nAsyncMapProcedures__tProcessBattle_005B113C.cpp
// Functions: 0x005b113c to 0x005b1da0, 6 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <sstream>
#include <string>
#include <vector>

#define TMETAMAPHEX_MAXIMUM_FIRST	// MATCH-ONLY: see unsorted/tMetaMapHex.h
#include "Common/DataStore/DataStoreInput.h"
#include "Common/Database/DatabaseID.h"
#include "Common/Exceptions/BaseException.h"
#include "Common/Log/LogStream.h"
#include "Meta/Servers/Map/MapCtlrS.h"
#include "Switch/Switch.h"
#include "unsorted/fn_0046180d_Vector.h"
#include "unsorted/fn_005430ad_owner.h"
#include "unsorted/fn_005717f7_vector.h"
#include "unsorted/fn_00571b81_vector.h"
#include "unsorted/fn_005a616c_class.h"
#include "unsorted/fn_005b74b8_owner.h"
#include "unsorted/fn_005b776b_owner.h"
#include "unsorted/fn_005c43e2_Holder.h"
#include "unsorted/fn_005c4627_Holder.h"
#include "unsorted/fn_005c4650_Holder.h"
#include "unsorted/fn_005c4679_Holder.h"
#include "unsorted/fn_005c46a2_Holder.h"
#include "unsorted/fn_005c46cb_Holder.h"
#include "unsorted/fn_005c46f4_Holder.h"
#include "unsorted/fn_005c471d_Holder.h"
#include "unsorted/fn_005c478f_Holder.h"
#include "unsorted/fn_005cefe0_owner.h"
#include "unsorted/nAsyncMapProcedures__tProcessBattle.h"
#include "unsorted/nStoredProcedureArguments__tDisplayCampaignEvent.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"
#include "unsorted/nStoredProcedureArguments__tRequestEmpireStatus__tRequestEmpireStatusResponse.h"
#include "unsorted/nStoredProcedureArguments__tSetPreparedMissionsIDRequest.h"	// whose name 0x00555f85 has
#include "unsorted/nSwitch__tUniqueName.h"
#include "unsorted/tAccessPointer_0060422e.h"
#include "unsorted/tCampaignInfo.h"
#include "unsorted/tHexPoint.h"
#include "unsorted/tIdiom.h"
#include "unsorted/tMapRelayS.h"
#include "unsorted/tMetaClientMapPanel.h"	// tMetaClientMapQueue, whose name 0x0058c2e1 has
#include "unsorted/tObject_0096eca8.h"	// tObject_00528ddb, whose name 0x0055e617 has
#include "unsorted/tPoliticalTensionMatrix.h"
#include "unsorted/tServCharacter.h"
#include "unsorted/tSpecEntry.h"

// 0x00404e8a, the string inserter, in unsorted/fn_00404000.cpp.
std::ostream& __cdecl fn_00404e8a( std::ostream& os, const std::string& str );
// 0x005d9901, an empire's full name, in unsorted/fn_005D913F.cpp.
std::string fn_005d9901( unsigned int param_1 );
// 0x005d9859, the layer of an empire, in the same file.
int fn_005d9859( int param_1 );
// The mission relay's name, in unsorted/fn_005B07E7.cpp.
extern std::string g_00c38828;

// MATCH-ONLY: leaves no code. Its calls below, after the switch, change the shares of VC6's inline
// budget, so that the first stream's `vbase destructor' (0x00401fd2) is expanded and the second's
// stays a call, as in the original; what changed that budget there is not recovered.
inline int fn_005b113c_budget( const int* p )
{
	return p[0] + p[1] * p[2] + p[3] * p[4];
}

// The callback for message 31, the status of an empire: sends a message when an empire comes close
// to winning or no longer is, or calls 0x005b25de.
// HYPOTHESIS: what the status values mean is not recovered beyond the two texts.
// MATCH-ONLY: the cast reaches the response's status (+0x10, 0x005e8f21) by the name the symbol
// table has.
// FUNCTION: STARFLEETOP 0x005b113c
void nAsyncMapProcedures::tProcessBattle::fn_005b113c( const nDataStore::tBuffer* buffer )
{
	nStoredProcedureArguments::tRequestEmpireStatus::tRequestEmpireStatusResponse response;
	nDataStore::tInput input( buffer );
	input >> response;

	fn_00719050();

	switch( ( (const tHexPoint&)response ).fn_005e8f21() )
	{
	case 1:
		fn_005b25de( 8 );
		break;
	case 2:
		{
			std::stringstream message;
			fn_00404e8a( message, fn_005d9901( field_1cc ) ) << " is close to winning!";
			fn_005cefe0_owner().fn_005cef7e( message.str(), 0, 2, 0 );
			break;
		}
	case 4:
		{
			std::stringstream message;
			fn_00404e8a( message, fn_005d9901( field_1c8 ) ) << " is no longer in danger of winning.";
			fn_005cefe0_owner().fn_005cef7e( message.str(), 0, 2, 0 );
			break;
		}
	case 8:
		fn_005b25de( 2 );
		break;
	}
	fn_005b113c_budget( (const int*)this ); fn_005b113c_budget( (const int*)this );
	fn_005b113c_budget( (const int*)this ); fn_005b113c_budget( (const int*)this );
}

// The callback for message 32, all the characters: sends each one's mission relay a campaign event
// about the empire at +0x1c8.
// HYPOTHESIS: what the events 8, 2 and 4 mean is not recovered; field_1d4 is taken to be the value
// 0x005b113c passes to 0x005b25de. With 2, the characters of the empire at +0x1cc get event 2 and
// the others event 4.
// MATCH-ONLY: the casts reach the response's result (0x006fd600), its characters (+0x10,
// 0x0058c2e1) and a character's name (0x005433a7) and empire (0x005434a3) by the names the symbol
// table has.
// FUNCTION: STARFLEETOP 0x005b1368
void nAsyncMapProcedures::tProcessBattle::fn_005b1368( const nDataStore::tBuffer* buffer )
{
	nStoredProcedureArguments::tGetCharactersRequest::tGetCharactersResponse response( 0 );
	nDataStore::tInput input( buffer );
	input >> response;

	fn_00719050();

	if( (int32)( (nException::tBaseException&)response ).tBaseException::GetFile() == nSwitch::tResponse::kSuccess )
	{
		std::vector<tServCharacter>& characters = (std::vector<tServCharacter>&)( (tMetaClientMapQueue&)response ).fn_0058c2e1();
		std::vector<tServCharacter>::iterator it;
		switch( field_1d4 )
		{
		case 8:
			for( it = characters.begin(); it != characters.end(); ++it )
				field_1c->fn_00714020( field_1c->fn_00713fd0( nSwitch::tUniqueName( g_00c38828, ( (fn_005430ad_owner&)*it ).fn_005433a7() ) ).Get(), 7,
					&nStoredProcedureArguments::tDisplayCampaignEvent( 8, field_1c8 ) );
			break;
		case 2:
			for( it = characters.begin(); it != characters.end(); ++it )
			{
				if( ( (fn_005430ad_owner&)*it ).fn_005434a3() == field_1cc )
					field_1c->fn_00714020( field_1c->fn_00713fd0( nSwitch::tUniqueName( g_00c38828, ( (fn_005430ad_owner&)*it ).fn_005433a7() ) ).Get(), 7,
						&nStoredProcedureArguments::tDisplayCampaignEvent( 2, field_1c8 ) );
				else
					field_1c->fn_00714020( field_1c->fn_00713fd0( nSwitch::tUniqueName( g_00c38828, ( (fn_005430ad_owner&)*it ).fn_005433a7() ) ).Get(), 7,
						&nStoredProcedureArguments::tDisplayCampaignEvent( 4, field_1c8 ) );
			}
			break;
		}
	}
	else
	{
		nLog::error << "Tried to get all the characters but failed" << nLog::report;
		throw;
	}
}

// The folded operator* (0x00604259), claimed in tMetaClientPlayerListPanel__tRemoveItem.cpp.
template<> int& tAccessPointer< int, int >::operator*();

// MATCH-ONLY: the access pointer 0x005b752d returns, under a name of its own: 0x005b1662 sets the
// unwind state before the lock's destructor, which the claimed copy of the pointer's destructor
// (0x0042c75e, unsorted/fn_0042C000.cpp) does not, so the copy VC6 emits here must not carry its
// name. VC6 copies a class returned through a cast member pointer, so the constructor passes the
// result's place itself; the bases keep the original's order of unwind states. The cast names the
// folded Done (0x005f4352) by its one symbol. As in TaskPrepareMatchedMission.cpp.
struct fn_005b1662_result
{
	fn_005b1662_result( void* const& controller )
	{
		typedef void ( fn_005b74b8_owner::*tMethod )( fn_005b1662_result* );
		( ( (fn_005b74b8_owner*)controller )->*( (tMethod)&fn_005b74b8_owner::fn_005b752d ) )( this );
	}

	char	field_00[sizeof( tAccessPointer_0060422e )];
};

struct fn_005b1662_guard : public fn_005b1662_result
{
	fn_005b1662_guard( void* const& controller ) : fn_005b1662_result( controller ) {}
	~fn_005b1662_guard() { ( (tOptex*)this )->tOptex::~tOptex(); }
};

struct fn_005b1662_campaign : public fn_005b1662_guard
{
	fn_005b1662_campaign( void* const& controller ) : fn_005b1662_guard( controller ) {}
	~fn_005b1662_campaign() { reinterpret_cast<tAccessPointer_0060422e*>( this )->Done(); }
};

// Updates the hex after a battle: works out the layers of the empires, the change of the victory
// points from the battle's result, and sets the points of the winner's layer. When they are down to
// the turnover value, the hex is won (0x005b1c10) or lost (0x005b1ce0); otherwise the news that
// 0x005be272 makes of the attacker and the hex is given out.
// HYPOTHESIS: the locals are named from the texts the function logs. The campaign's number at +0xbc
// selects the points; its meaning is not recovered.
// MATCH-ONLY: the casts reach the request's result (0x0055e617) and flag (0x00555f85), the campaign
// (0x005b752d, 0x00604259), the controller's settings (0x005b776b) and the relay's object
// (0x005c19a3) by the names the symbol table has.
// FUNCTION: STARFLEETOP 0x005b1662
void nAsyncMapProcedures::tProcessBattle::fn_005b1662()
{
	long delta = ( (tObject_00528ddb&)field_44 ).fn_0055e617();
	if( delta == 0 )
	{
		nLog::info << "Update Hex.  The battle was a draw so return from function." << nLog::report;
		return;
	}

	nLog::info << "Update Hex.  fHighestDefenderRace:= " << (int)field_8c << ", fHighestAttackerRace:= " << field_88 << nLog::report;

	int defenderLayer = fn_005d9859( field_8c );
	int attackerLayer = fn_005d9859( field_88 );
	int winnerLayer = fn_005d9859( field_80 );
	if( winnerLayer == -1 )
		winnerLayer = attackerLayer;

	nLog::info << "Update Hex.  fHexRace:= " << (int)field_80 << nLog::report;
	nLog::info << "Update Hex.  defenderlayer:= " << defenderLayer << nLog::report;
	nLog::info << "Update Hex.  attackerLayer:= " << attackerLayer << nLog::report;
	nLog::info << "Update Hex.  winnerLayer:= " << winnerLayer << nLog::report;

	if( defenderLayer == -1 )
	{
		if( attackerLayer == -1 )
		{
			nLog::info << "Update Hex.  Some NPC is attacking an NPC hex.  Default to Empire defense." << nLog::report;
			defenderLayer = 0;
			attackerLayer = 0;
		}
		else
		{
			nLog::info << "Update Hex.  Someone is attacking a NPC hex or a NEUTRAL hex. Default to the attacker's layer." << nLog::report;
			defenderLayer = attackerLayer;
		}
	}
	else if( attackerLayer == -1 )
	{
		nLog::info << "Update Hex.  An NPC is attacking an orion or empire hex.  Default to the defender's layer." << nLog::report;
		attackerLayer = defenderLayer;
	}

	fn_005b1662_campaign campaign( field_1c0 );
	long victoryPointModifier = ( (fn_005c43e2_Holder*)( (fn_005b776b_owner*)field_1c0 )->fn_005b776b() )->FUN_005c44e2( ( (tCampaignInfo&)*(tAccessPointer< int, int >&)campaign ).m_bc );
	nLog::info << "Update Hex.  victoryPointModifier:=" << victoryPointModifier << nLog::report;

	bool attackerRaceSameHexRace = field_88 == field_80;
	nLog::info << "Update Hex.  attackerRaceSameHexRace:= " << attackerRaceSameHexRace << ", delta:= " << delta << nLog::report;

	switch( delta )
	{
	default:
		nLog::info << "Update Hex.  Fell through to default!  victoryPointModifier:=0" << nLog::report;
		victoryPointModifier = 0;
		break;
	case 4:
		nLog::info << "Update Hex.  Attacker Lost" << nLog::report;
		if( attackerRaceSameHexRace )
			victoryPointModifier = -victoryPointModifier;
		break;
	case 3:
		victoryPointModifier = ( (fn_005c43e2_Holder*)( (fn_005b776b_owner*)field_1c0 )->fn_005b776b() )->FUN_005c4462();
		if( attackerRaceSameHexRace )
			victoryPointModifier = -victoryPointModifier;
		break;
	case 2:
		victoryPointModifier = ( (fn_005c43e2_Holder*)( (fn_005b776b_owner*)field_1c0 )->fn_005b776b() )->FUN_005c4462();
		if( !attackerRaceSameHexRace )
			victoryPointModifier = -victoryPointModifier;
		break;
	case 1:
		nLog::info << "Update Hex.  Attacked" << nLog::report;
		if( !attackerRaceSameHexRace )
			victoryPointModifier = -victoryPointModifier;
		break;
	}
	nLog::info << "Update Hex.  Done with switch on delta. victoryPointModifier:=" << victoryPointModifier << nLog::report;

	if( ( (const nStoredProcedureArguments::tSetPreparedMissionsIDRequest&)field_44 ).fn_00555f85() )
		victoryPointModifier *= ( (fn_005c43e2_Holder*)( (fn_005b776b_owner*)field_1c0 )->fn_005b776b() )->FUN_005c450c();

	long turnoverVPsForAHex = ( (fn_005c471d_Holder*)( (fn_005b776b_owner*)field_1c0 )->fn_005b776b() )->FUN_005c471d() * field_90.fn_0053a3bc( winnerLayer );
	nLog::info << "Update Hex.  turnoverVPsForAHex:=" << turnoverVPsForAHex << nLog::report;

	if( delta == 3 )
	{
		if( field_90.fn_0053a414( winnerLayer ) + victoryPointModifier >= turnoverVPsForAHex )
			field_90.fn_0053a602( field_90.fn_0053a414( winnerLayer ) + victoryPointModifier, winnerLayer );
	}
	else
	{
		nLog::info << "Update Hex. Not an AI Solo Battle so setting current victory points" << nLog::report;
		field_90.fn_0053a602( field_90.fn_0053a414( winnerLayer ) + victoryPointModifier, winnerLayer );
	}

	// The points are kept between zero and the layer's maximum (0x0053a3bc).
	field_90.fn_0053a602(
		0 > ( field_90.fn_0053a3bc( winnerLayer ) < field_90.fn_0053a414( winnerLayer ) ? field_90.fn_0053a3bc( winnerLayer ) : field_90.fn_0053a414( winnerLayer ) )
			? 0
			: ( field_90.fn_0053a3bc( winnerLayer ) < field_90.fn_0053a414( winnerLayer ) ? field_90.fn_0053a3bc( winnerLayer ) : field_90.fn_0053a414( winnerLayer ) ),
		winnerLayer );

	if( field_90.fn_0053a414( winnerLayer ) <= turnoverVPsForAHex )
	{
		nLog::info << "Update Hex. fTheHex.GetCurrentVictoryPoints( winnerLayer ) <= turnoverVPsForAHex" << nLog::report;
		if( field_80 == 0x17 && attackerLayer == defenderLayer && fn_005d9859( field_88 ) != -1 )
		{
			nLog::info << "Update Hex. Hex Won winnerLayer:=" << winnerLayer << ", fHighestAttackerRace:=" << field_88 << nLog::report;
			fn_005b1c10( winnerLayer, field_88 );
		}
		else
		{
			nLog::info << "Update Hex. Hex Lost winnerLayer:=" << winnerLayer << ", fHighestAttackerRace:=" << field_88 << "fHexRace:=" << (int)field_80 << nLog::report;
			fn_005b1ce0( winnerLayer, field_88, field_80 );
		}
	}
	else if( field_88 != field_80 )
	{
		fn_005a616c_class().fn_005a61c0(
			( (fn_005c19a3_Object*)( (tMapRelayS*)field_1c4 )->fn_005c19a3() )->fn_005be272( ( (tMapCtlrS*)field_1c0 )->fn_005bac96( field_88 ), field_90 ),
			0, 1, 2, 0 );
	}
}

// Gives out the news that 0x005bdc65 makes of the hex and the second argument, and scales the hex's
// value for the first argument by the controller's number (0x005c46f4).
// HYPOTHESIS: both arguments are empires, the keys of the hex's values; the second is kept at +0x1cc.
// MATCH-ONLY: the casts reach the controller's object (0x005b776b) and its number, and the relay's
// object (0x005c19a3), by the names the symbol table has.
// FUNCTION: STARFLEETOP 0x005b1c10
void nAsyncMapProcedures::tProcessBattle::fn_005b1c10( int32 param_1, int32 param_2 )
{
	fn_005b2029( param_1, param_2 );

	fn_005a616c_class().fn_005a61c0(
		( (fn_005c19a3_Object*)( (tMapRelayS*)field_1c4 )->fn_005c19a3() )->fn_005bdc65( ( (tMapCtlrS*)field_1c0 )->fn_005bac96( param_2 ), field_90 ),
		0, 1, 2, 0 );

	long value = ( (fn_005c46f4_Holder*)( (fn_005b776b_owner*)field_1c0 )->fn_005b776b() )->FUN_005c46f4() * field_90.fn_0053a3bc( param_1 );
	field_90.fn_0053a602( value, param_1 );

	field_1cc = param_2;
}

// Calls 0x005b2029 with the first argument and 0x17 and, unless the empires at +0x88 and +0x80 are
// the same, gives out the news that 0x005bde4e makes of the third argument, the hex and the second.
// HYPOTHESIS: the arguments are empires; what the value 0x17 means is not recovered.
// MATCH-ONLY: the cast reaches the relay's object (0x005c19a3) by the name the symbol table has.
// FUNCTION: STARFLEETOP 0x005b1ce0
void nAsyncMapProcedures::tProcessBattle::fn_005b1ce0( int32 param_1, int32 param_2, int32 param_3 )
{
	fn_005b2029( param_1, 0x17 );

	if( field_88 != field_80 )
		fn_005a616c_class().fn_005a61c0(
			( (fn_005c19a3_Object*)( (tMapRelayS*)field_1c4 )->fn_005c19a3() )->fn_005bde4e( ( (tMapCtlrS*)field_1c0 )->fn_005bac96( param_3 ), field_90,
				( (tMapCtlrS*)field_1c0 )->fn_005bac96( param_2 ) ),
			0, 1, 2, 0 );

	field_1c8 = field_80;
}

// MATCH-ONLY: calls the string vector's copy constructor by the name its body is claimed under.
template<> inline std::vector< std::string >::vector( const std::vector< std::string >& _X )
{
	( (fn_0046180d_Vector*)this )->fn_0046180d_Vector::fn_0046180d_Vector( (const fn_0046180d_Vector&)_X );
}

// MATCH-ONLY: calls the pointer vector's copy constructor by the name its body is claimed under.
inline fn_005717f7_vector::fn_005717f7_vector( const fn_00571b81_vector& x )
{
	( (fn_00571b81_vector*)this )->fn_00571b81_vector::fn_00571b81_vector( x );
}

// Works out how the tensions between the battle's two empires (the request's, 0x00559cb4, and the
// one at +0x80) change with its result.
// HYPOTHESIS: the two lists are the empires' names and a number for each. The range test is true for
// every number, so the original never gets past it, and it stores neither tension.
// MATCH-ONLY: the casts reach the request's numbers (0x0055e617, 0x00559cb4), and the controller's
// object (0x005b776b) with its lists and factors, by the names the symbol table has. The tension's
// second member is added to as a signed number.
// FUNCTION: STARFLEETOP 0x005b1da0
void nAsyncMapProcedures::tProcessBattle::fn_005b1da0()
{
	int result = ( (tObject_00528ddb&)field_44 ).fn_0055e617();
	int empire = ( (tSpecEntry&)field_44 ).fn_00559cb4();

	tPoliticalTensionMatrix::tPoliticalTensionVector::tPoliticalTension tension1;
	tPoliticalTensionMatrix::tPoliticalTensionVector::tPoliticalTension tension2;

	bool excluded = false;
	if( empire >= 0x10 || empire <= 0x11 )
		excluded = true;

	if( field_80 != 0x17 && empire != 0x17 && !excluded )
	{
		field_160.fn_0053b478( empire, field_80, tension1 );
		field_160.fn_0053b478( field_80, empire, tension2 );

		std::vector< std::string > names( *(const std::vector< std::string >*)( (fn_005c478f_Holder*)( (fn_005b776b_owner*)field_1c0 )->fn_005b776b() )->FUN_005c4818() );
		fn_005717f7_vector values( *(const fn_00571b81_vector*)( (fn_005c478f_Holder*)( (fn_005b776b_owner*)field_1c0 )->fn_005b776b() )->FUN_005c4835() );

		bool found = false;
		int index = 0;
		std::vector< std::string >::iterator it;
		for( it = names.begin(); it != names.end(); ++it )
		{
			if( empire == ( (tMapCtlrS*)field_1c0 )->fn_005baa25( *it ) )
			{
				found = true;
				break;
			}
			++index;
		}

		int value1 = 10;
		if( found )
			value1 = (int)values.m_first[index];
		else
			nLog::error << "tMissionComplete::UpdatePoliticalTensionMatrix(), can't find empire for Incs" << nLog::report;

		found = false;
		index = 0;
		for( it = names.begin(); it != names.end(); ++it )
		{
			if( field_80 == ( (tMapCtlrS*)field_1c0 )->fn_005baa25( *it ) )
			{
				found = true;
				break;
			}
			++index;
		}

		int value2 = 10;
		if( found )
			value2 = (int)values.m_first[index];
		else
			nLog::error << "tMissionComplete::UpdatePoliticalTensionMatrix(), can't find empire for Incs" << nLog::report;

		if( result == 0 )
		{
			(int32&)tension1.field_0x10 += ( (fn_005c4627_Holder*)( (fn_005b776b_owner*)field_1c0 )->fn_005b776b() )->FUN_005c4627() * value1;
			(int32&)tension2.field_0x10 += ( (fn_005c4627_Holder*)( (fn_005b776b_owner*)field_1c0 )->fn_005b776b() )->FUN_005c4627() * value2;
		}
		else if( result == 1 )
		{
			(int32&)tension1.field_0x10 += ( (fn_005c4679_Holder*)( (fn_005b776b_owner*)field_1c0 )->fn_005b776b() )->FUN_005c4679() * value1;
			(int32&)tension2.field_0x10 += ( (fn_005c46a2_Holder*)( (fn_005b776b_owner*)field_1c0 )->fn_005b776b() )->FUN_005c46a2() * value2;
		}
		else if( result == -1 )
		{
			(int32&)tension1.field_0x10 += ( (fn_005c4650_Holder*)( (fn_005b776b_owner*)field_1c0 )->fn_005b776b() )->FUN_005c4650() * value1;
			(int32&)tension2.field_0x10 += ( (fn_005c46cb_Holder*)( (fn_005b776b_owner*)field_1c0 )->fn_005b776b() )->FUN_005c46cb() * value2;
		}
	}
}
