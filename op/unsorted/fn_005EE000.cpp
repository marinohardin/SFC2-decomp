#include "unsorted/fn_00402fe2_sstream.h"
#include <string>

#include "Common/Log/LogStream.h"
#include "Common/Thread/Optex.h"
#include "unsorted/tCurrentTime.h"
#include "Tiger/tstring.h"
#include "unsorted/tVisObject.h"

void fn_0060d7c6();
bool fn_0046a62d( char* name );
void fn_004d353e( long arg1, long arg2 );
extern std::string g_00c394d0; // HYPOTHESIS: the control group name, defined in fn_005ED8E5.cpp
extern std::string g_00c394c0; // HYPOTHESIS: the control name, defined in fn_005ED8E5.cpp
extern std::string g_00c394b0; // HYPOTHESIS: the timer group name, defined in fn_005ED8E5.cpp
extern std::string g_00c39490; // HYPOTHESIS: the timer name, defined in fn_005ED8E5.cpp

#include "unsorted/tMatchedMission.h"
// The sub-object at +0x18 is a tMatchedMission; 0x0045bd12 is its assignment.
class fn_0045bd12_owner
{
public:
	void fn_0045bd12( const fn_0045bd12_owner* other ) { *(tMatchedMission*)this = *(const tMatchedMission*)other; }
};

#include "unsorted/fn_00534f60_owner.h"
// The declaration that stood here is in that header; the blank lines keep this unit's
// line numbers.
#include <vector>
#include "unsorted/tSetupScript.h"
#include "unsorted/tShip.h"


#include "unsorted/fn_005ee1f6_owner.h"










































// MATCH-ONLY: inline in the SDK; Optex.h declares it only. Its out-of-line copy (0x004297fa) is
// claimed in tClientCharacter.cpp. With the body in view the compiler knows Leave cannot throw, so
// the guard's release sets no unwind state first.
inline void tOptex::Leave() throw()
{
	if( fUse != tThreadState::kIgnoreThreadObject )
	{
		if( fUseCriticalSections )
		{
			::LeaveCriticalSection( &fpSharedInfo->fCriticalSection );
		}
		else if( --fpSharedInfo->fRecurseCount > 0 )
		{
			::InterlockedDecrement( &fpSharedInfo->fLockCount );
		}
		else
		{
			fpSharedInfo->fThreadId = 0;
			if( ::InterlockedDecrement( &fpSharedInfo->fLockCount ) > 0 )
				::SetEvent( fEvent );
		}
	}
}

inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// FUNCTION: STARFLEETOP 0x005ee15c
bool fn_005ee1f6_owner::fn_005ee15c( void* argument )
{
	tOptex::tGuard guard( &f_19c );
	fn_005ee800( argument, true );
	return true;
}

// FUNCTION: STARFLEETOP 0x005ee1a9
bool fn_005ee1f6_owner::fn_005ee1a9( void* argument )
{
	tOptex::tGuard guard( &f_19c );
	fn_005ee800( argument, false );
	return true;
}

// FUNCTION: STARFLEETOP 0x005ee1f6
unsigned char fn_005ee1f6_owner::fn_005ee1f6()
{
	f_19c.Enter();
	unsigned char result = f_04;
	f_19c.Leave();
	return result;
}

// FUNCTION: STARFLEETOP 0x005ee218
std::string fn_005ee1f6_owner::fn_005ee218()
{
	tOptex::tGuard guard( &f_19c );
	return f_8c;
}

// FUNCTION: STARFLEETOP 0x005ee289
unsigned char fn_005ee1f6_owner::fn_005ee289()
{
	f_19c.Enter();
	unsigned char result = f_44;
	f_19c.Leave();
	return result;
}

// FUNCTION: STARFLEETOP 0x005ee2ab
long fn_005ee1f6_owner::fn_005ee2ab()
{
	tOptex::tGuard guard( &f_19c );
	// HYPOTHESIS: the type at +0x78 is not identified; the symbol table names its accessor
	// 0x0055f269 under tCurrentTime.
	tCurrentTime* time = reinterpret_cast<tCurrentTime*>( f_78 );
	return ( time->fn_0055f269() * time->fn_0055f269() ) % 5;
}

// FUNCTION: STARFLEETOP 0x005ee30a
unsigned char* fn_005ee1f6_owner::fn_005ee30a()
{
	f_19c.Enter();
	unsigned char* result = f_b4;
	f_19c.Leave();
	// MATCH-ONLY: two returns keep the address in a register across Leave (add esi, 0xb4); one
	// return recomputes it after the call. The original's real shape is not recovered.
	if ( result )
		return result;
	return result;
}

#include "Source/entity/entity_physical.h"
#include "unsorted/c_00447bbb.h"
#include "unsorted/c_00546027.h"
#include "unsorted/fn_00419be0_owner.h"
#include "unsorted/fn_00437d8d_Object.h"
#include "unsorted/tAIHelmOfficer.h"
#include "unsorted/tEntity.h"
#include "unsorted/tPlayingTeamInfo.h"
#include "unsorted/tShipSystemMask.h"
#include "unsorted/tShipSystems.h"
#include "unsorted/tShuttleBaySystem.h"
#include "unsorted/tStoresState.h"

int __fastcall fn_00437550( const char* object );

// MATCH-ONLY: 0x005ee32d turns the answer of 0x00437d8d into a truth value (setne al) before it
// tests it. The local gives the setne and __forceinline the inlining; the original's form is not known.
__forceinline bool fn_005ee32d_test( fn_00437d8d_Object* system )
{
	bool result;
	return system && ( result = system->fn_00437d8d() != 0 );
}

// HYPOTHESIS: finds the ship an entity stands for, as tState_Skirmish's 0x00482963 does: the one
// with the entity's database ID, in the team with the entity's fleet ID. The fleet ID comes from
// the ship's system at offset 0x14c instead when 0x00437d8d says so. f_b4 is the mission's vector
// of teams.
// MATCH-ONLY: the casts reach the classes the callees are claimed on.
// FUNCTION: STARFLEETOP 0x005ee32d
c_00546027* fn_005ee1f6_owner::fn_005ee32d( tObject_0042496f* entity )
{
	int id = ( (fn_00419be0_owner*)entity )->fn_00419be0();
	fn_00437d8d_Object* system = (fn_00437d8d_Object*)( (tShipSystems*)entity->field_0xad4 )->vfunction84();
	int fleet;
	if( !fn_005ee32d_test( system ) )
		fleet = entity->field_0x60;
	else
		fleet = fn_00437550( (const char*)system );

	std::vector< tPlayingTeamInfo >& teams = (std::vector< tPlayingTeamInfo >&)f_b4;
	for( std::vector< tPlayingTeamInfo >::iterator team = teams.begin(); team != teams.end(); ++team )
	{
		if( fleet == team->field_0x28 )
		{
			for( std::vector< tShip >::iterator ship = team->field_0x3c.begin(); ship != team->field_0x3c.end(); ++ship )
			{
				bool found;
				{
					nDatabase::tID shipID( id );
					found = ship->GetID() == shipID;
				}
				if( found )
					return (c_00546027*)ship;
			}
		}
	}
	return 0;
}

// HYPOTHESIS: gives an entity the damage, the stores, the officers and the name of its ship in the
// mission, as 0x004828ad does.
// MATCH-ONLY: the casts reach the classes the callees are claimed on.
// FUNCTION: STARFLEETOP 0x005ee3f7
void fn_005ee1f6_owner::fn_005ee3f7( tObject_0042496f* entity )
{
	if( entity )
	{
		c_00546027* ship = fn_005ee32d( entity );
		if( ship )
		{
			tShipSystemMask mask;
			mask.fn_00447aa7( entity );
			( (c_00447bbb*)&mask )->fn_00447bbb( (c_00447bbb_arg*)ship->fn_005462de(), (c_00447bbb_arg*)&ship->fn_005462e5(), ship->fn_005462ec() );
			ship->fn_005462de()->fn_00451045( 0, 0 );
			mask.fn_00447b7a( entity );
			( (tPhysicalEntity*)entity )->vfunction43( (char*)( (const std::string&)( (tAIHelmOfficer*)ship )->fn_005462d0() ).c_str() );
		}
	}
}

// HYPOTHESIS: a __stdcall free function, or a member that does not use this; the type of the
// object whose byte at +0x33 it clears is not identified.
// FUNCTION: STARFLEETOP 0x005ee4bf
void __stdcall fn_005ee4bf( unsigned char* object, bool clear )
{
	if ( object != 0 && clear )
	{
		object[ 0x33 ] = 0;
	}
}

// HYPOTHESIS: adds three small counts of a stores state (+0xf5, +0xf8, +0xfb) to the counts they
// raise, then loads the missiles; what each count means is not recovered.
// MATCH-ONLY: the casts reach the getter on the class it is claimed on.
// FUNCTION: STARFLEETOP 0x005ee4d5
void fn_005ee1f6_owner::fn_005ee4d5( tStoresState* stores )
{
	if( stores )
	{
		int third = stores->mfb;
		int total = stores->mf8;
		int first = stores->mf5;
		int missiles = third * 6;
		total += first;
		total += third;
		if( missiles )
			stores->m0c.m18 += missiles;
		if( total )
			stores->mf2 += total;
		if( first )
			stores->m112[1] += first;

		tStoresState::tMissileInfo info( *(tStoresState::tMissileInfo*)( (c_00427db2*)stores )->fn_0055e60f() );
		int count = info.fn_004517e1();
		int reloads = info.fn_00451c40();
		info.fn_00451c2d();
		if( reloads > 0 )
		{
			int wanted = count * 2;
			if( wanted > info.fn_00451cdb() + info.fn_00451cac() )
			{
				info.fn_0045193a( wanted );
				( (tStoresState::tMissileInfo*)( (c_00427db2*)stores )->fn_0055e60f() )->fn_0045154e( &info );
			}
		}
	}
}

extern float g_007969c0;	// 5.0f

// MATCH-ONLY: 0x005ee4bf is claimed as a free __stdcall function; 0x005ee5d4 loads its own object
// into ecx for the call, as for a member that does not use this.
typedef void (fn_005ee1f6_owner::*fn_005ee4bf_member)( unsigned char*, bool );
inline fn_005ee4bf_member fn_005ee4bf_asMember( void (__stdcall *function)( unsigned char*, bool ) )
{
	union
	{
		void (__stdcall *function)( unsigned char*, bool );
		fn_005ee4bf_member member;
	} call;
	call.function = function;
	return call.member;
}

// HYPOTHESIS: records the damage, the stores and the officers of an entity on its ship in the
// mission. The object is the one the members of fn_005ee1f6_owner use.
// MATCH-ONLY: the casts reach the classes the callees are claimed on.
// FUNCTION: STARFLEETOP 0x005ee5d4
void tMatchedMission::fn_005ee5d4( tEntity *pEntity )
{
	if( pEntity )
	{
		tObject_0042496f* entity = (tObject_0042496f*)pEntity;
		c_00546027* ship = ( (fn_005ee1f6_owner*)this )->fn_005ee32d( entity );
		if( ship )
		{
			tShipSystemMask mask;
			tShuttleBaySystem* bay = (tShuttleBaySystem*)( (tShipSystems*)entity->field_0xad4 )->vfunction89();
			if( bay )
			{
				bay->fn_0044ec9a( g_007969c0 );
				bay->fn_0044f071( g_007969c0 );
			}
			mask.fn_00447aa7( entity );
			tDamageState damage;
			tStoresState stores;
			tOfficerList officers;
			( (fn_005ee1f6_owner*)this )->fn_005ee4d5( (tStoresState*)mask.fn_00447ce4() );
			( (c_00447bbb*)&mask )->fn_00447c21( (c_00450e41*)&damage, (c_004457b7*)&stores, (c_004526cb*)&officers );
			bool clear = false;
			fn_00437d8d_Object* system = (fn_00437d8d_Object*)( (tShipSystems*)entity->field_0xad4 )->vfunction84();
			if( system )
				clear = system->fn_00437d8d() != 0;
			( ( (fn_005ee1f6_owner*)this )->*fn_005ee4bf_asMember( fn_005ee4bf ) )( (unsigned char*)&damage, clear );
			ship->fn_00546325( (int)&damage );
			ship->fn_00546480( (int)&stores );
			ship->fn_00546787( (int)&officers );
		}
	}
}

// HYPOTHESIS: the log text names tMissionCtrlC::StartMultiplayerGame(), so this may be that
// member and the class here tMissionCtrlC.
// FUNCTION: STARFLEETOP 0x005ee757
void fn_005ee1f6_owner::fn_005ee757()
{
	tOptex::tGuard guard( &f_19c );
	fn_0060d7c6();
	nLog::info << "MNE: tMissionCtrlC::StartMultiplayerGame() -> To Briefing Screen" << nLog::report;
	fn_0046a62d( "RunCampaign" );
}

// FUNCTION: STARFLEETOP 0x005ee7b7
void fn_005ee1f6_owner::fn_005ee7b7()
{
	tOptex::tGuard guard( &f_19c );
	fn_0060d7c6();
	fn_0046a62d( "RunCampaign" );
}

// FUNCTION: STARFLEETOP 0x005ee800
void fn_005ee1f6_owner::fn_005ee800( void* argument, bool flag )
{
	tOptex::tGuard guard( &f_19c );
	f_04 = 1;
	reinterpret_cast<fn_0045bd12_owner*>( &f_06[ 0x18 - 0x06 ] )->fn_0045bd12(
		reinterpret_cast<fn_0045bd12_owner*>( static_cast<unsigned char*>( argument ) + 0x18 ) );
	g_00c2f468.fn_00534f60();
	f_05 = flag;
	fn_005ee894();
	fn_005ef111( 2 );
}

// FUNCTION: STARFLEETOP 0x005ee872
unsigned char fn_005ee1f6_owner::fn_005ee872()
{
	f_19c.Enter();
	unsigned char result = f_05;
	f_19c.Leave();
	return result;
}

#include "Meta/MetaDatabase/StoredProcedures/MissionProcedures/ReadyToPlayRequest.h"
#include "unsorted/fn_0042a480_object.h"
#include "unsorted/tAccessPointer_0060422e.h"
#include "unsorted/tObject_0092deb4.h"

std::ostream& __cdecl fn_00404e8a( std::ostream& os, const std::string& str );
tMatchedMission* fn_005edc3b();

// The folded operator* (0x00604259), claimed in tMetaClientPlayerListPanel__tRemoveItem.cpp.
template<> int& tAccessPointer< int, int >::operator*();

// MATCH-ONLY: the cast names the folded Done (0x005f4352) by its one symbol, as
// unsorted/fn_00531000.cpp does.
template<> inline tAccessPointer< fn_0042a480_object, tSingleAccessWrapper< fn_0042a480_object > >::~tAccessPointer()
{
	reinterpret_cast<tAccessPointer_0060422e*>( this )->Done();
}

// HYPOTHESIS: the log text names tMissionCtrlC::SetupTeams(), so this may be that member. It tells
// the setup script about the player's own team and, when f_05 is set, about the teams of kinds
// 1 and 3 that have their flag set. f_b4 is the mission's vector of teams.
// MATCH-ONLY: the casts name the folded operator* (0x00604259) by its one symbol.
// FUNCTION: STARFLEETOP 0x005ee894
void fn_005ee1f6_owner::fn_005ee894()
{
	tOptex::tGuard guard( &f_19c );
	std::string name( "" );
	std::vector< tPlayingTeamInfo >& teams = (std::vector< tPlayingTeamInfo >&)f_b4;
	for( std::vector< tPlayingTeamInfo >::iterator team = teams.begin(); team != teams.end(); ++team )
	{
		int value = team->field_0x1c;
		int id = team->field_0x28;
		name = team->field_0xc;
		if( team->field_0x2c == ( (fn_0042a480_object&)*(tAccessPointer< int, int >&)gObject_0092deb4->fn_004d16b2() ).FUN_0042a9ba() )
		{
			fn_00404e8a( nLog::info << "MNE: tMissionCtrlC::SetupTeams(): Found my team ", name ) << nLog::report;
			( (fn_0042a480_object&)*(tAccessPointer< int, int >&)gObject_0092deb4->fn_004d16b2() ).FUN_0042a66b( id );
			( (tSetupScript &)g_00c2f468 ).fn_005352d5( tString( name ), id, value );
			fn_005eea68( id, team->field_0x3c, team->field_0x54 );
		}
		if( f_05 )
		{
			switch( team->field_0x4c )
			{
			case 1:
			case 3:
				if( team->field_0x54 )
				{
					( (tSetupScript &)g_00c2f468 ).fn_005353e7( id, 0, value );
					fn_005eea68( id, team->field_0x3c, team->field_0x54 );
				}
				break;
			}
		}
	}
}

// HYPOTHESIS: hands the name and the ID of each ship to the setup script, as 0x00480abf does. The
// symbol table calls this nDataStore::tStreamable::~tStreamable, from the vftable the inlined copy
// of the ID stores.
// MATCH-ONLY: the original reads shipID.GetObjectID(). The linker shares that body with
// tBaseException::GetFile (0x006fd600, both return the field at +0x0c), and the symbol table has
// only the second name, so the call is written with it, as in fn_00480000.cpp.
// FUNCTION: STARFLEETOP 0x005eea68
void fn_005ee1f6_owner::fn_005eea68( int param_1, const std::vector< class tShip > & ships, bool param_3 )
{
	tOptex::tGuard guard( &f_19c );
	int index = 0;
	for( std::vector< tShip >::const_iterator ship = ships.begin(); ship != ships.end(); ++ship )
	{
		std::string name = ship->fn_00546296();
		nDatabase::tID shipID = ship->GetID();
		int32u id = (int32u)( (nException::tBaseException &)shipID ).tBaseException::GetFile();
		if( param_3 )
			( (tSetupScript &)g_00c2f468 ).fn_0053535f( param_1, name.c_str(), index, 0, 0, id );
		else
			( (tSetupScript &)g_00c2f468 ).fn_0053533e( name.c_str(), index, 0, 0, id );
		index++;
	}
}

// HYPOTHESIS: takes the request that says a mission is ready to play: keeps the number of its IDs and
// marks (field_0x50) the teams whose ID is among them and whose flag is not set.
// FUNCTION: STARFLEETOP 0x005eeb64
void fn_005ee1f6_owner::fn_005eeb64( const nStoredProcedureArguments::tReadyToPlayRequest& request )
{
	tOptex::tGuard guard( &f_19c );
	if( request.fA == 0 )
	{
		gObject_0092deb4->vfunction114( 0 );
		fn_005ef111( 3 );
		fn_005eeca9( request.fB.size() );
		if( !request.fB.empty() )
		{
			std::vector< tPlayingTeamInfo >& teams = (std::vector< tPlayingTeamInfo >&)*( (fn_005ee1f6_owner*)fn_005edc3b() )->fn_005ee30a();
			nStoredProcedureArguments::tReadyToPlayRequest copy( request );
			for( std::vector< tPlayingTeamInfo >::iterator team = teams.begin(); team != teams.end(); ++team )
			{
				if( !team->field_0x54 )
				{
					for( std::vector< nDatabase::tID >::iterator id = copy.fB.begin(); id != copy.fB.end(); ++id )
					{
						if( team->field_0x2c == *id )
							team->field_0x50 = 1;
					}
				}
			}
		}
	}
}

// The implicit copy constructor, emitted for 0x005eeb64's local copy of the request.
// FUNCTION: STARFLEETOP 0x005eec60 ??0tReadyToPlayRequest@nStoredProcedureArguments@@QAE@ABV01@@Z

// FUNCTION: STARFLEETOP 0x005eeca9
void fn_005ee1f6_owner::fn_005eeca9( unsigned char value )
{
	f_198 = value;
}

// FUNCTION: STARFLEETOP 0x005eecb6
unsigned char fn_005ee1f6_owner::fn_005eecb6()
{
	return f_198;
}

// FUNCTION: STARFLEETOP 0x005eecbd
void fn_005ee1f6_owner::fn_005eecbd( const std::string& text )
{
	tOptex::tGuard guard( &f_19c );
	std::stringstream stream;
	fn_00404e8a( fn_00404e8a( stream, f_14c ), text ) << std::endl;
	f_14c = stream.str();
}

// FUNCTION: STARFLEETOP 0x005eed93
void fn_005ee1f6_owner::fn_005eed93()
{
	f_14c.erase();
}

// FUNCTION: STARFLEETOP 0x005eeda7
void fn_005ee1f6_owner::fn_005eeda7()
{
	tOptex::tGuard guard( &f_19c );
	// MATCH-ONLY: the claim at 0x004d353e is declared void; its result is reached through a cast.
	tVisObject* object = ( (tVisObject* (*)( long, long )) fn_004d353e )( (long) g_00c394d0.c_str(), (long) g_00c394c0.c_str() );
	if ( object )
	{
		object->vfunction24( tString( f_14c ) );
	}
}

// FUNCTION: STARFLEETOP 0x005eee39
void fn_005ee1f6_owner::fn_005eee39( long value )
{
	tOptex::tGuard guard( &f_19c );
	std::stringstream stream;
	stream << value;
	f_15c = stream.str();
}

// FUNCTION: STARFLEETOP 0x005eeee1
void fn_005ee1f6_owner::fn_005eeee1( long value )
{
	tOptex::tGuard guard( &f_19c );
	std::stringstream stream;
	stream << value;
	f_16c = stream.str();
}

// FUNCTION: STARFLEETOP 0x005eef89
void fn_005ee1f6_owner::fn_005eef89()
{
	tOptex::tGuard guard( &f_19c );
	// MATCH-ONLY: the claim at 0x004d353e is declared void; its result is reached through a cast.
	tVisObject* object = ( (tVisObject* (*)( long, long )) fn_004d353e )( (long) g_00c394b0.c_str(), (long) g_00c39490.c_str() );
	if ( object )
	{
		object->vfunction24( tString( f_15c ) );
	}
}

// 0x005edfc5 is here, not with its neighbours in fn_005ED8E5.cpp: it needs Leave known not to throw,
// as this unit has it, and 0x005edda5 there needs the opposite.
// MATCH-ONLY: the SDK's inline tOptex destructor with its body in view (the game's copy is 0x004296c8,
// claimed in tClientCharacter.cpp). 0x005edfc5 sets no unwind state before the call, so the compiler
// knew it cannot throw; here that takes the throw().
inline tOptex::~tOptex() throw()
{
	if( fUse != tThreadState::kIgnoreThreadObject )
	{
		if( fUseCriticalSections && fpSharedInfo != NULL )
		{
			::DeleteCriticalSection( &fpSharedInfo->fCriticalSection );
		}

		if( fEvent != NULL )
		{
			::CloseHandle( fEvent );
		}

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

#include "unsorted/fn_0052db22_owner.h"
#include "unsorted/fn_005edda5_object.h"
#include "unsorted/fn_0053cf1f_owner.h"
#include "unsorted/fn_005f0775_owner.h"
#include "unsorted/tAccessPointer_0060422e.h"
#include "unsorted/tMissionCompleteResults.h"
#include "unsorted/tMissionRelayC.h"
#include "unsorted/tObject_0096ed60.h"
#include "unsorted/tTeamMissionCompleteResults.h"

// MATCH-ONLY: the range erase is written out in unsorted/fn_0053CD72.cpp (0x0053cf30).
template<> std::vector< tObject_0053d20b >::iterator std::vector< tObject_0053d20b >::erase( iterator first, iterator last );

// MATCH-ONLY: the cast names the folded Done (0x005f4352) by its one symbol, as
// unsorted/fn_005C68CE.cpp does.
template<> inline tAccessPointer< std::vector< int >, tSingleAccessWrapper< std::vector< int > > >::~tAccessPointer()
{
	reinterpret_cast<tAccessPointer_0060422e*>( this )->Done();
}

// HYPOTHESIS: takes no argument; its result is not used here.
void fn_0052c643();

// HYPOTHESIS: puts a result for every team of the mission into the relay's results, with what the
// global object at 0x0096ed60 recorded for the team (its first member, a vector), and has the relay
// send them; the flag says that a record has its last byte set and the one before it clear.
// MATCH-ONLY: the casts reach the classes the callees are claimed on.
// FUNCTION: STARFLEETOP 0x005edfc5
void tMatchedMission::fn_005edfc5()
{
	fn_005edda5_object* self = reinterpret_cast<fn_005edda5_object*>( this );
	tOptex::tGuard guard( &self->field_19c );
	{
		tSingleAccessWrapper< std::vector< int > >::iPtr results = ( (fn_005f0775_owner*)self->field_00 )->fn_005f0775();
		bool flag = false;
		( (tMissionCompleteResults&)*(tAccessPointer< int, int >&)results ).m_20.clear();

		tTeamMissionCompleteResults result;
		for( std::vector< tPlayingTeamInfo >::iterator team = self->field_18.field_9c.begin(); team != self->field_18.field_9c.end(); ++team )
		{
			result.field_0x20 = team->field_0x3c;
			result.field_0xc = team->field_0x28;
			result.field_0x10 = team->field_0x2c;

			bool found = false;
			fn_0052db22_owner& records = (fn_0052db22_owner&)gObject_0096ed60;
			fn_0052db22_elem* record;
			for( record = records.m_4; record != records.m_8; ++record )
			{
				if( record->m_00 == result.field_0xc )
				{
					found = true;
					break;
				}
			}
			fn_0052c643();
			if( found )
			{
				result.field_0x30 = record->m_04;
				result.field_0x34 = record->m_08;
				result.field_0x38 = record->m_0c;
				result.field_0x4c = record->m_10;
				result.field_0x3c = record->m_14;
				result.field_0x50 = record->m_24;
				result.field_0x54 = record->m_28;
				if( record->m_2d && !record->m_2c )
					flag = true;
			}
			( (fn_0053cf1f_owner&)( (tMissionCompleteResults&)*(tAccessPointer< int, int >&)results ).m_20 ).fn_0053cf1f( (int)&result );
		}
		( (tAccessPointer_0060422e&)results ).Done();
		self->field_04 = false;
		( (tMissionRelayC*)self->field_00 )->fn_005f04b2( flag );
	}
}
