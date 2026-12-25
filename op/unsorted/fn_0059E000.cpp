// Unit:      unsorted/fn_0059E000.cpp
// Functions: 0x0059e8bf to 0x0059efe8, 8 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <vector>

#include "unsorted/c_00546027.h"
#include "unsorted/tCompressedPosition.h"
#include "unsorted/tShip.h"
#include "Switch/Switch.h"
#include "Common/Settings.h"
#include "unsorted/c_0054628e.h"
#include "unsorted/c_005cf073_Object.h"
#include "unsorted/fn_005430ad_owner.h"
#include "unsorted/fn_005d2a41_Object.h"
#include "unsorted/nAsyncScoreProcedures__tMissionComplete.h"
#include "unsorted/nStoredProcedureArguments__tAwardMedal.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"
#include "unsorted/nStoredProcedureArguments__tKillCharactersRequest.h"
#include "unsorted/nStoredProcedureArguments__tRequestPostMissionTeamUpdate.h"
#include "unsorted/nStoredProcedureArguments__tRequestRemoveBase.h"
#include "unsorted/tAddressMgr.h"
#include "unsorted/tNotifierAgent.h"
#include "unsorted/tObject_005d27f1.h"

// MATCH-ONLY: declared only, so that the destructor is called out of line (0x0053d691).
template<> std::vector< nDatabase::tID >::~vector();

// HYPOTHESIS: fn_005d481f returns the server settings; name not known.
tSettings* fn_005d481f();

c_005cf073_Object* fn_005b6e73();
long __stdcall fn_005b6edd( long classType );

// HYPOTHESIS: the class that owns 0x0059eb2f and 0x0059ebbe. 0x0059e8bf calls the first on its own
// object, so it is probably nAsyncScoreProcedures::tMissionComplete; field_1c is that class's switch.
class fn_0059eb2f_owner
{
public:
	void fn_0059eb2f( std::vector<tShip>& ships, tCompressedPosition position );
	void fn_0059ebbe( tShip* ship, tCompressedPosition position );

	int8u field_00[0x1c];
	nSwitch::tSwitch* field_1c;
};

// HYPOTHESIS: the element of tMissionComplete's field_214: a character and the medal it is awarded.
struct fn_0059ed42_elem
{
	fn_0059ed42_elem( const nDatabase::tID& id, int32 medal ) : m_00( id ), m_10( medal ) {}

	nDatabase::tID m_00;
	int32 m_10;
};

// For each team of the mission whose character is among those given: asks for the bases it lost to
// be removed and the character to be killed, or keeps an update of the team for later.
// HYPOTHESIS: the team's result holds a tID at +0x10 and its ships at +0x20.
// MATCH-ONLY: the casts call 0x005434b1, 0x0059eb2f and 0x0055e877 on the classes they are claimed on.
// FUNCTION: STARFLEETOP 0x0059e8bf
void nAsyncScoreProcedures::tMissionComplete::fn_0059e8bf( std::vector< tServCharacter >& characters )
{
	nStoredProcedureArguments::tKillCharactersRequest request;
	for( std::vector< tObject_0053d20b >::iterator team = field_58.m_20.begin(); team != field_58.m_20.end(); ++team )
	{
		for( std::vector< tServCharacter >::iterator it = characters.begin(); it != characters.end(); ++it )
		{
			if( it->GetID() == *reinterpret_cast< const nDatabase::tID* >( &team->fPad_04[3] ) )
			{
				tCompressedPosition position( (int)( (fn_005430ad_owner*)it )->fn_005434b1().fn_0055f269(), (int)( (fn_005430ad_owner*)it )->fn_005434b1().fn_005e8f21() );
				if( it->fn_00543400() )
				{
					long removeBases = 1;
					fn_005d481f()->GetValue( "Score/Base/RemoveDestroyedBases", &removeBases );
					if( removeBases )
						( (fn_0059eb2f_owner*)this )->fn_0059eb2f( *reinterpret_cast< std::vector< tShip >* >( &team->fPad_04[7] ), position );
					const_cast< std::vector< nDatabase::tID >& >( ( (nStoredProcedureArguments::tGetCharactersRequest&)request ).fn_0055e877() ).push_back( it->GetID() );
				}
				else
				{
					nStoredProcedureArguments::tRequestPostMissionTeamUpdate update( *reinterpret_cast< const nDatabase::tID* >( &team->fPad_04[3] ), !it->fn_0054340c(), *reinterpret_cast< const std::vector< tShip >* >( &team->fPad_04[7] ), position, field_204 );
					field_bc.fn_0059f06b( update );
				}
				break;
			}
		}
	}
	if( ( (nStoredProcedureArguments::tGetCharactersRequest&)request ).fn_0055e877().size() > 0 )
		field_1c->fn_00714020( tAddressMgr::Instance()->GetCharacterRelayAddress().Get(), 0xb, &request );
}

// HYPOTHESIS: 0x005462de and 0x00546264 are tShip's (the element size and layout agree), but they
// are claimed on c_00546027, so the calls go through that class. The first returns the damage
// state at +0x90; only the low byte of the second's result is tested.
// FUNCTION: STARFLEETOP 0x0059eb2f
void fn_0059eb2f_owner::fn_0059eb2f( std::vector<tShip>& ships, tCompressedPosition position )
{
	for ( std::vector<tShip>::iterator ship = ships.begin(); ship != ships.end(); ++ship )
	{
		tDamageState* damage = reinterpret_cast<tDamageState*>( reinterpret_cast<c_00546027*>( ship )->fn_005462de() );
		if ( !damage->field_0x25[14] && (int8u) reinterpret_cast<c_00546027*>( ship )->fn_00546264() )
			fn_0059ebbe( ship, position );
	}
}

// Sends the request to remove a base.
// MATCH-ONLY: the original calls 0x005b6edd as a member of the object 0x005b6e73 returns (it sets
// ecx), but it is claimed as a free __stdcall function; the union calls it under that name.
// FUNCTION: STARFLEETOP 0x0059ebbe
void fn_0059eb2f_owner::fn_0059ebbe( tShip* ship, tCompressedPosition position )
{
	union
	{
		long (__stdcall* function)( long );
		long (c_005cf073_Object::*member)( long );
	} classFlag;
	classFlag.function = fn_005b6edd;
	int32u owner = ( (c_0054628e*)ship )->fn_0054628e();
	int32u flag = ( fn_005b6e73()->*classFlag.member )( ship->fn_00546292() );
	nStoredProcedureArguments::tRequestRemoveBase request( position, flag, owner );
	field_1c->fn_00714020( ( (fn_005d2a41_Object*)fn_005d27f1() )->fn_005d30c2().Get(), 5, &request );
}

// Tells the notifier about each character of the mission.
// FUNCTION: STARFLEETOP 0x0059ec64
void nAsyncScoreProcedures::tMissionComplete::fn_0059ec64()
{
	fn_0059ecdd();
	fn_0059ed42();

	tNotifierAgent agent;
	for( std::vector<tServCharacter>::iterator it = field_ac.begin(); it != field_ac.end(); ++it )
	{
		agent.fn_005cbe74( it->GetID() );
		agent.fn_005cbc48( it->GetID() );
	}
}

// HYPOTHESIS: the elements of field_bc are streamable; their class is not recovered.
// FUNCTION: STARFLEETOP 0x0059ecdd
void nAsyncScoreProcedures::tMissionComplete::fn_0059ecdd()
{
	for( fn_00565382_Elem* it = field_bc.m4; it != field_bc.m8; ++it )
		field_1c->fn_00714020( ( (fn_005d2a41_Object*)fn_005d27f1() )->fn_005d30c2().Get(), 3, (const nDataStore::tStreamable*)it );
}

// FUNCTION: STARFLEETOP 0x0059ed42
void nAsyncScoreProcedures::tMissionComplete::fn_0059ed42()
{
	for( fn_0059ed42_elem* it = (fn_0059ed42_elem*)field_214.field_4; it != (fn_0059ed42_elem*)field_214.field_8; ++it )
	{
		nStoredProcedureArguments::tAwardMedal request( it->m_00, it->m_10 );
		nSwitch::tSwitch::fn_00713b20()->fn_00714020( tAddressMgr::Instance()->GetCharacterRelayAddress().Get(), 0xd, &request );
	}
}

// Awards the character each medal whose flag is set.
// HYPOTHESIS: field_214 is a std::vector of the element above: 0x0059f0af is its push_back and
// 0x0059f0c0 its insert of one element. The cast is needed while the header declares it otherwise.
// FUNCTION: STARFLEETOP 0x0059edcc
void nAsyncScoreProcedures::tMissionComplete::fn_0059edcc( const nDatabase::tID& id, int32u medals )
{
	if( medals & 0x20 )
		( (std::vector< fn_0059ed42_elem >&)field_214 ).push_back( fn_0059ed42_elem( id, 0x20 ) );
	if( medals & 0x40 )
		( (std::vector< fn_0059ed42_elem >&)field_214 ).push_back( fn_0059ed42_elem( id, 0x40 ) );
	if( medals & 0x80 )
		( (std::vector< fn_0059ed42_elem >&)field_214 ).push_back( fn_0059ed42_elem( id, 0x80 ) );
	if( medals & 0x100 )
		( (std::vector< fn_0059ed42_elem >&)field_214 ).push_back( fn_0059ed42_elem( id, 0x100 ) );
	if( medals & 0x200 )
		( (std::vector< fn_0059ed42_elem >&)field_214 ).push_back( fn_0059ed42_elem( id, 0x200 ) );
	if( medals & 0x400 )
		( (std::vector< fn_0059ed42_elem >&)field_214 ).push_back( fn_0059ed42_elem( id, 0x400 ) );
	if( medals & 0x800 )
		( (std::vector< fn_0059ed42_elem >&)field_214 ).push_back( fn_0059ed42_elem( id, 0x800 ) );
	if( medals & 0x1000 )
		( (std::vector< fn_0059ed42_elem >&)field_214 ).push_back( fn_0059ed42_elem( id, 0x1000 ) );
}

// Awards the character the one medal that goes with the value.
// FUNCTION: STARFLEETOP 0x0059efe8
void nAsyncScoreProcedures::tMissionComplete::fn_0059efe8( const nDatabase::tID& id, int32 level )
{
	int32 medal;
	switch( level )
	{
	case 1:
		medal = 1;
		break;
	case 3:
		medal = 2;
		break;
	case 4:
		medal = 4;
		break;
	case 6:
		medal = 8;
		break;
	case 7:
		medal = 0x10;
		break;
	default:
		return;
	}
	( (std::vector< fn_0059ed42_elem >&)field_214 ).push_back( fn_0059ed42_elem( id, medal ) );
}
