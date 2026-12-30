// It brings windows.h in before tDateAndTime, whose GetCurrentTime its macro renames.
#include "Common/Thread/Optex.h"

#include <algorithm>
#include <string>
#include <vector>

#include "Common/Exceptions/Validate.h"
#include "Common/Log/LogStream.h"
#include "Common/Thread/AccessPointer.h"
#include "Meta/Servers/Mission/AsynchMissionProcedures/tTaskPrepareMatchedMission.h"
#include "Source/entity/entity_physical.h"
#include "unsorted/fn_0045beac_object.h"
#include "unsorted/fn_00483387_owner.h"
#include "unsorted/fn_00533b23_elem.h"
#include "unsorted/fn_0053f25c_owner.h"
#include "unsorted/fn_005419ed_owner.h"
#include "unsorted/fn_005430ad_owner.h"
#include "unsorted/fn_005717f7_vector.h"
#include "unsorted/fn_0057a481_object.h"
#include "unsorted/fn_00581aaf_object.h"
#include "unsorted/fn_005828d0_object.h"
#include "unsorted/fn_00582908_object.h"
#include "unsorted/fn_00582ccb_owner.h"
#include "unsorted/fn_00582dab_owner.h"
#include "unsorted/fn_00585802_owner.h"
#include "unsorted/fn_00585b42_owner.h"
#include "unsorted/fn_00585b5d_owner.h"
#include "unsorted/fn_00586017_owner.h"
#include "unsorted/fn_0058b243_owner.h"
#include "unsorted/fn_00598e8d_owner.h"
#include "unsorted/nAsyncMissionProcedures__tChooseMission.h"
#include "unsorted/tAccessPointer_0060422e.h"
#include "unsorted/tMatchedMission.h"
#include "unsorted/tMetaLocationSpec.h"
#include "unsorted/tMetaMapHex.h"
#include "unsorted/tMissionProfile.h"
#include "unsorted/tPlayingTeamInfo.h"
#include "unsorted/tServCharacter.h"
#include "unsorted/tObject_0042772f.h"
#include "unsorted/tTaskAssignTeams.h"
#include "unsorted/fn_0053aa7a_find.h"
using nException::tBaseException;

// The original reports this file under its full source path; a #line directive cannot carry it
// (the compiler's listing step fails on a file it cannot open), so the macro names it itself.
#undef validate
#define validate( expr )											\
	if( !(expr) )													\
	{																\
		nException::tValidationFailed failed( #expr, "F:\\Projects\\Taldren\\Projects\\SFC2_5\\Meta\\Servers\\Mission\\AsynchMissionProcedures\\TaskPrepareMatchedMission.cpp", __LINE__ );	\
		failed.ReportException();											\
	}

std::ostream& __cdecl fn_00404e8a( std::ostream& os, const std::string& str );

// Defined in unsorted/fn_0053F000.cpp (0x0053f34e).
template<> std::basic_ostream<char, std::char_traits<char> >& std::basic_ostream<char, std::char_traits<char> >::operator<<( unsigned long _X );

// The copy unsorted/fn_00582000.cpp defines (0x00582926).
namespace std
{
template<> void _Random_shuffle( char* _F, char* _L, int* );
};

// Defined in unsorted/fn_00427382.cpp (0x004277ae).
template<> std::vector< tPoliticalTensionMatrix::tPoliticalTensionVector::tPoliticalTension >::~vector();

// The folded operator* (0x00604259), claimed in tMetaClientPlayerListPanel__tRemoveItem.cpp.
template<> int& tAccessPointer< int, int >::operator*();

// MATCH-ONLY: the access pointer 0x00582d40 returns, under a name of its own. 0x00581eb2 expands its
// destructor before this unit defines ~tOptex, so the copy VC6 emits for the unwinding is not the
// original's (0x0042c75e, claimed in unsorted/fn_0042C000.cpp) and must not carry its name. VC6
// copies a class returned through a cast member pointer, so the constructor passes the result's
// place itself; taking the task and not the owner keeps the original's registers, and the bases its
// order of unwind states. The cast names the folded Done (0x005f4352) by its one symbol, as
// unsorted/fn_0057F000.cpp does.
struct fn_00581eb2_result
{
	fn_00581eb2_result( fn_00581aaf_object* task )
	{
		typedef void ( fn_00582ccb_owner::*tMethod )( fn_00581eb2_result* );
		( ( (fn_00582ccb_owner*)task->field_08 )->*( (tMethod)&fn_00582ccb_owner::fn_00582d40 ) )( this );
	}

	char	field_00[sizeof( tAccessPointer_0060422e )];
};

struct fn_00581eb2_guard : public fn_00581eb2_result
{
	fn_00581eb2_guard( fn_00581aaf_object* task ) : fn_00581eb2_result( task ) {}
	~fn_00581eb2_guard() { ( (tOptex*)this )->tOptex::~tOptex(); }
};

struct fn_00581eb2_campaign : public fn_00581eb2_guard
{
	fn_00581eb2_campaign( fn_00581aaf_object* task ) : fn_00581eb2_guard( task ) {}
	~fn_00581eb2_campaign() { reinterpret_cast<tAccessPointer_0060422e*>(this)->Done(); }
};

// HYPOTHESIS: the vector of maps at +0xc4 of the mission's entry, from its use here.
// MATCH-ONLY: the list of scores is declared as fn_005717f7_vector for the name of its destructor.
// FUNCTION: STARFLEETOP 0x00581c65
int32u tTaskPrepareMatchedMission::fn_00581c65()
{
	int bestMap = 0;
	const fn_0053d60f_arg* mission = ( (tMissionProfile*)( (fn_0057a481_object*)field_10 )->fn_0057a481() )->field_0c.field_0c;
	const std::vector< fn_00533b23_elem >& maps = *(const std::vector< fn_00533b23_elem >*)&mission->field_80[0xc4 - 0x80];
	int numMaps = maps.size();
#line 122
	validate( numMaps > 0 );
#line 114
	if( numMaps > 1 )
	{
		fn_005717f7_vector scores;
		int index = 0;
		for( std::vector< fn_00533b23_elem >::const_iterator i = maps.begin(); i != maps.end(); ++i, ++index )
		{
			int score = 0;
			fn_00533b23_elem map = maps[index];
			tMetaMapHex* hex = (tMetaMapHex*)( (fn_0057a481_object*)field_10 )->fn_0057a49d();
			int terrain = fn_00581c46( hex->fn_0053a31c(), map.field_0 );
			int planet = fn_00581c46( hex->fn_0053a33c(), map.field_4 );
			int base = fn_00581c46( hex->fn_0053a35c(), map.field_8 );
			planet *= ( (fn_00585802_owner*)( (fn_00598e8d_owner*)field_08 )->fn_00598e8d() )->fn_00585802();
			terrain *= ( (fn_00585b42_owner*)( (fn_00598e8d_owner*)field_08 )->fn_00598e8d() )->fn_00585b42();
			base *= ( (fn_00585b5d_owner*)( (fn_00598e8d_owner*)field_08 )->fn_00598e8d() )->fn_00585b5d();
			score = planet + terrain + base;
			( (tObject_0042772f*)&scores )->fn_0042772f( score );
		}

		int bestScore = (int)scores.m_first[0];
		for( int j = 1; j < numMaps; ++j )
		{
			if( (int)scores.m_first[j] > bestScore )
			{
				bestScore = (int)scores.m_first[j];
				bestMap = j;
			}
		}
	}
	return bestMap;
}

// Returns one of the server's strings, chosen by the mission's hex.
// HYPOTHESIS: the object at +0x3b4 is the matched mission, by the point at +0x60; the vector of
// strings is the one fn_00585bde_owner.h places at the same offset.
// FUNCTION: STARFLEETOP 0x00581e15
std::string tTaskPrepareMatchedMission::fn_00581e15()
{
	int count = ( (std::vector< std::string >*)( (fn_00586017_owner*)( (fn_00598e8d_owner*)field_08 )->fn_00598e8d() )->fn_00586126() )->size();
	int x = ( (tMatchedMission*)( (fn_0057a481_object*)field_10 )->fn_0057a488() )->field_60.fn_0055f269();
	int y = ( (tMatchedMission*)( (fn_0057a481_object*)field_10 )->fn_0057a488() )->field_60.fn_005e8f21();
	int index = x * y % count;
	return ( *(std::vector< std::string >*)( (fn_00586017_owner*)( (fn_00598e8d_owner*)field_08 )->fn_00598e8d() )->fn_00586126() )[index];
}

// Fills the matched mission from the mission's profile, the character it is chosen for and the
// server's clock and settings.
// HYPOTHESIS: the object is a tTaskPrepareMatchedMission and the one at +0x10 the tChooseMission
// procedure; the casts name the classes the members' functions are claimed on.
// FUNCTION: STARFLEETOP 0x00581eb2
void fn_00581aaf_object::fn_00581eb2()
{
	tMissionProfile* profile = (tMissionProfile*)( (fn_0057a481_object*)field_10 )->fn_0057a481();
	const fn_0053d60f_arg* info = profile->field_0c.field_0c;
	tMatchedMission* mission = (tMatchedMission*)( (fn_0057a481_object*)field_10 )->fn_0057a488();
	tPoliticalTensionMatrix::tPoliticalTensionVector noTensions;

	mission->field_fc = ( (const fn_005430ad_owner*)( (fn_0058b243_owner*)field_10 )->fn_0058b243() )->fn_00543551();
	fn_00404e8a( fn_00404e8a( nLog::info, *(const std::string*)( (fn_0057a481_object*)field_10 )->fn_0057a4a4() ) << "Client match host at IP: (", mission->field_fc ) << ")" << nLog::report;

	std::string text( "Metaverse" );
	std::random_shuffle( text.begin(), text.end() );
	mission->field_10c = text;
	mission->field_11c = ( (tTaskPrepareMatchedMission*)this )->fn_00581b70();
	mission->field_12c = ( (fn_00586017_owner*)( (fn_00598e8d_owner*)field_08 )->fn_00598e8d() )->fn_00586068();
	( (tTaskPrepareMatchedMission*)this )->fn_00582776();

	const tPoliticalTensionMatrix::tPoliticalTensionVector* tensions = ( (nAsyncMissionProcedures::tChooseMission*)field_10 )->fn_0057a42f( ( (fn_005430ad_owner*)( (fn_0058b243_owner*)field_10 )->fn_0058b243() )->fn_005434a3() );
	*(fn_0045beac_object*)&mission->field_b4 = *(const fn_0045beac_object*)( tensions != NULL ? tensions : &noTensions );

	bool found = false;
	std::vector< tTeamInfo >::iterator team;
	for( team = profile->field_0c.field_10.begin(); team != profile->field_0c.field_10.end(); ++team )
	{
		if( team->field_60.field_0x10 == 3 )
		{
			found = true;
			break;
		}
	}

	bool useDefault = false;
	if( found && team != profile->field_0c.field_10.end() )
	{
		nDatabase::tID characterID = team->field_60.field_0x1c;
		if( characterID.IsValid() )
		{
			tServCharacter* character = ( (nAsyncMissionProcedures::tChooseMission*)field_10 )->fn_0057a3c5( characterID );
			if( character != NULL )
			{
				const tPoliticalTensionMatrix::tPoliticalTensionVector* enemyTensions = ( (nAsyncMissionProcedures::tChooseMission*)field_10 )->fn_0057a42f( ( (fn_005430ad_owner*)character )->fn_005434a3() );
				if( enemyTensions != NULL )
					*(fn_0045beac_object*)&mission->field_d4 = *(const fn_0045beac_object*)enemyTensions;
				else
					useDefault = true;
			}
			else
				useDefault = true;
		}
		else
			useDefault = true;
	}
	else
		useDefault = true;
	if( useDefault )
		*(fn_0045beac_object*)&mission->field_d4 = *(const fn_0045beac_object*)&noTensions;

	mission->field_60 = tHexPoint( profile->field_64, profile->field_68 );
	mission->field_74 = ( (tTaskPrepareMatchedMission*)this )->fn_00581e15();
	mission->field_0c = tDateAndTime::GetCurrentTime();
	mission->field_1c = info->field_14;
	mission->field_2c = ( (tTaskPrepareMatchedMission*)this )->fn_00581c65();
	mission->field_30 = ( (fn_00582dab_owner*)field_08 )->fn_00582dab();
	( (tTaskPrepareMatchedMission*)this )->fn_005822ae( mission->field_84, *(tMetaMapHex*)( (fn_0057a481_object*)field_10 )->fn_0057a49d() );

	fn_00581eb2_campaign campaign( this );
	mission->field_f4 = ( (tCampaignInfo&)*(tAccessPointer< int, int >&)campaign ).m_b8;
	mission->field_f8 = ( (tCampaignInfo&)*(tAccessPointer< int, int >&)campaign ).m_bc;
	( (tAccessPointer_0060422e&)campaign ).Done();
	mission->field_130 = ( (fn_0053f25c_owner*)field_0c )->fn_0053f26c();
}

// FUNCTION: STARFLEETOP 0x005822ae
void tTaskPrepareMatchedMission::fn_005822ae( tMetaLocationSpec& location, tMetaMapHex& hex )
{
	location.fRange = 0;
	location.fLocationWhoHexFlags = 0;

	int32 key = 0;
	// HYPOTHESIS: the location codes are stored as integers in the map that the
	// current tMetaMapHex declaration models as having float values.
	switch( *(const int32*)&hex.fn_0053a2fc().find( key )->second )
	{
		case 0:  location.fLocationWhoHexFlags = 0x000008; break;
		case 1:  location.fLocationWhoHexFlags = 0x000010; break;
		case 2:  location.fLocationWhoHexFlags = 0x000020; break;
		case 3:  location.fLocationWhoHexFlags = 0x000080; break;
		case 4:  location.fLocationWhoHexFlags = 0x000100; break;
		case 5:  location.fLocationWhoHexFlags = 0x000040; break;
		case 6:  location.fLocationWhoHexFlags = 0x000400; break;
		case 7:  location.fLocationWhoHexFlags = 0x000200; break;
		case 23: location.fLocationWhoHexFlags = 0x000800; break;
	}

	key = 1;
	switch( *(const int32*)&hex.fn_0053a2fc().find( key )->second )
	{
		case 8:  location.fLocationWhoHexFlags = 0x001000; break;
		case 9:  location.fLocationWhoHexFlags = 0x002000; break;
		case 10: location.fLocationWhoHexFlags = 0x004000; break;
		case 11: location.fLocationWhoHexFlags = 0x008000; break;
		case 12: location.fLocationWhoHexFlags = 0x010000; break;
		case 13: location.fLocationWhoHexFlags = 0x020000; break;
		case 14: location.fLocationWhoHexFlags = 0x040000; break;
		case 15: location.fLocationWhoHexFlags = 0x080000; break;
	}

	location.fLocationObjectFlags = 0;
	switch( hex.fn_0053a35c() )
	{
		case 1:
			location.fLocationObjectFlags |= 0x07c0;
			break;
		case 2:
			location.fLocationObjectFlags |= 0x07c0;
			break;
		case 4:
			location.fLocationObjectFlags |= 0x07c0;
			break;
		case 8:
			location.fLocationObjectFlags |= 0x07c0;
			break;
		case 16:
			location.fLocationObjectFlags |= 0x07c0;
			break;
	}

	switch( hex.fn_0053a33c() )
	{
		case 0x0007:
		case 0x0038:
		case 0x01c0:
		case 0x0e00:
			location.fLocationObjectFlags |= 0x7800;
			break;
	}

	int32 terrain = hex.fn_0053a31c();
	if( terrain & 0x00fc0000 )
		location.fLocationObjectFlags |= 0x04;
	if( terrain & 0x02000000 )
		location.fLocationObjectFlags |= 0x08;
	if( terrain & 0x00000fc0 )
		location.fLocationObjectFlags |= 0x01;
	if( terrain & 0x0003f000 )
		location.fLocationObjectFlags |= 0x02;
	if( terrain & 0x01000000 )
		location.fLocationObjectFlags |= 0x10;
	if( terrain & 0x0000003f )
		location.fLocationObjectFlags |= 0x20;
}

// The SDK's inline tOptex destructor, the same body tClientCharacter.cpp claims as the game's
// copy (0x004296c8).
// MATCH-ONLY: 0x00582480 sets no unwind state before calling it, which the compiler leaves out
// only when it sees this body; 0x00581eb2 does set one, so no throw() here (it drops both).
inline tOptex::~tOptex()
{
	if (fUse != tThreadState::kIgnoreThreadObject) {
		if (fUseCriticalSections && fpSharedInfo != NULL)
			::DeleteCriticalSection(&fpSharedInfo->fCriticalSection);
		if (fEvent != NULL)
			::CloseHandle(fEvent);
		if (fFileMapping == NULL) {
			delete fpSharedInfo;
		} else {
			::UnmapViewOfFile(fpSharedInfo);
			::CloseHandle(fFileMapping);
		}
	}
}

// Lists the mission's players: for each team whose slot has a character, fills a tPlayingTeamInfo
// from the character and the slot, adds the IDs of the character's ships to the vector at +0x04,
// and adds the record to the matched mission.
// HYPOTHESIS: the meanings above. The casts name the classes the members' and the folded functions
// are claimed on: tID::GetObjectID is tBaseException::GetFile (0x006fd600).
// FUNCTION: STARFLEETOP 0x00582480
void fn_00581aaf_object::fn_00582480()
{
	tMissionProfile* profile = (tMissionProfile*)( (fn_0057a481_object*)field_10 )->fn_0057a481();
	fn_00404e8a( nLog::info, *(const std::string*)( (fn_0057a481_object*)field_10 )->fn_0057a4a4() ) << "================= PLAYING TEAMS =================" << nLog::report;

	for( std::vector< tTeamInfo >::iterator team = profile->field_0c.field_10.begin(); team != profile->field_0c.field_10.end(); ++team )
	{
		nDatabase::tID characterID = team->field_60.field_0x1c;
		if( !characterID.IsValid() )
			continue;

		tServCharacter* character = ( (nAsyncMissionProcedures::tChooseMission*)field_10 )->fn_0057a3c5( characterID );
		if( character == NULL )
			continue;

		tPlayingTeamInfo info;
		info.field_0xc = ( (const fn_005430ad_owner*)character )->fn_00543459();
		info.field_0x1c = ( (fn_005430ad_owner*)character )->fn_00543495();
		info.field_0x20 = ( (tPhysicalEntity*)character )->tPhysicalEntity::vfunction34();
		info.field_0x24 = ( (fn_005430ad_owner*)character )->fn_0054349c();
		info.field_0x28 = team->field_60.field_0xc;
		info.field_0x4c = team->field_60.field_0x10;
		info.field_0x2c = character->GetID();
		info.field_0x54 = !character->fn_0054340c();
		fn_00404e8a( nLog::info, *(const std::string*)( (fn_0057a481_object*)field_10 )->fn_0057a4a4() ) << "=== ID: (" << (int32u)( (tBaseException&)info.field_0x2c ).tBaseException::GetFile()
			<< ") Idx: (" << info.field_0x28 << ( info.field_0x54 ? ") AI" : ") HUMAN" ) << nLog::report;

		fn_0042c709_ptr shipCache = ( (const fn_005430ad_owner*)character )->fn_005434f7();
		if( !( ( (fn_00582908_object&)shipCache ).fn_00582908() && ( (const std::vector< fn_005419e4_entry >&)*(tAccessPointer< int, int >&)shipCache ).size() > 0 ) )
		{
			nException::tValidationFailed failed( "shipCache.IsValid() && ( shipCache->size() > 0 )", "F:\\Projects\\Taldren\\Projects\\SFC2_5\\Meta\\Servers\\Mission\\AsynchMissionProcedures\\TaskPrepareMatchedMission.cpp", 511 );
			failed.ReportException();
		}
		if( !( (fn_00582908_object&)shipCache ).fn_00582908() )
			continue;

		for( std::vector< fn_005419e4_entry >::const_iterator ship = ( (const std::vector< fn_005419e4_entry >&)*(tAccessPointer< int, int >&)shipCache ).begin();
			ship != ( (const std::vector< fn_005419e4_entry >&)*(tAccessPointer< int, int >&)shipCache ).end(); ++ship )
		{
			( (std::vector< nDatabase::tID >*)field_04 )->push_back( ( (const fn_005419ed_owner*)ship )->fn_005419ed() );
		}

		( (fn_00483387_owner&)( (tMatchedMission*)( (fn_0057a481_object*)field_10 )->fn_0057a488() )->field_9c ).fn_00483387( (int)&info );
	}
}

// Fills the matched mission's values at +0xac and +0xb0 where they are still unset (-2).
// HYPOTHESIS: the meaning; the casts name the classes the members' functions are claimed on.
// FUNCTION: STARFLEETOP 0x00582776
void tTaskPrepareMatchedMission::fn_00582776()
{
	tMatchedMission* mission = (tMatchedMission*)( (fn_0057a481_object*)field_10 )->fn_0057a488();
	if( mission->field_b0 == -2 || mission->field_ac == -2 )
	{
		int race = ( (fn_005430ad_owner*)( (fn_0058b243_owner*)field_10 )->fn_0058b243() )->fn_005434a3();
		tTaskAssignTeams task( field_0c, field_08, field_10, 0 );
		if( mission->field_ac == -2 )
			fn_00582842( 0x20000, task.fn_0057efe0( 0x20000, ( (fn_005828d0_object*)this )->fn_005828d0(), race ) );
		if( mission->field_b0 == -2 )
			fn_00582842( 0x40000, task.fn_0057efe0( 0x40000, ( (fn_005828d0_object*)this )->fn_005828d0(), race ) );
	}
}

// Stores a team's value in the matched mission, at +0xac or +0xb0 by the team's relation, where
// that one is still unset (-2).
// HYPOTHESIS: the meaning; the cast names the class the member's function is claimed on.
// FUNCTION: STARFLEETOP 0x00582842
void tTaskPrepareMatchedMission::fn_00582842( int32u param_1, int param_2 )
{
	tMatchedMission* mission = (tMatchedMission*)( (fn_0057a481_object*)field_10 )->fn_0057a488();
	switch( param_1 )
	{
		case 0x10000:
			break;
		case 0x20000:
		case 0x30000:
			if( mission->field_ac == -2 )
				mission->field_ac = param_2;
			break;
		case 0x40000:
		case 0x50000:
			if( mission->field_b0 == -2 )
				mission->field_b0 = param_2;
			break;
		case 0x60000:
			break;
		case 0x70000:
			break;
		default:
			{
				nException::tValidationFailed failed( "false", "F:\\Projects\\Taldren\\Projects\\SFC2_5\\Meta\\Servers\\Mission\\AsynchMissionProcedures\\TaskPrepareMatchedMission.cpp", 597 );
				failed.ReportException();
			}
			break;
	}
}
