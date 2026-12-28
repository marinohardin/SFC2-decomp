// It brings windows.h in before tDateAndTime, whose GetCurrentTime its macro renames.
#include "Common/Thread/Optex.h"

#include <algorithm>
#include <string>
#include <vector>

#include "Common/Log/LogStream.h"
#include "Common/Thread/AccessPointer.h"
#include "Meta/Servers/Mission/AsynchMissionProcedures/tTaskPrepareMatchedMission.h"
#include "unsorted/fn_0045beac_object.h"
#include "unsorted/fn_0053f25c_owner.h"
#include "unsorted/fn_005430ad_owner.h"
#include "unsorted/fn_0057a481_object.h"
#include "unsorted/fn_00581aaf_object.h"
#include "unsorted/fn_00582ccb_owner.h"
#include "unsorted/fn_00582dab_owner.h"
#include "unsorted/fn_00586017_owner.h"
#include "unsorted/fn_0058b243_owner.h"
#include "unsorted/fn_00598e8d_owner.h"
#include "unsorted/nAsyncMissionProcedures__tChooseMission.h"
#include "unsorted/tAccessPointer_0060422e.h"
#include "unsorted/tMatchedMission.h"
#include "unsorted/tMetaLocationSpec.h"
#include "unsorted/tMetaMapHex.h"
#include "unsorted/tMissionProfile.h"

std::ostream& __cdecl fn_00404e8a( std::ostream& os, const std::string& str );

// The copy unsorted/fn_00582000.cpp defines (0x00582926).
namespace std
{
template<> void _Random_shuffle( char* _F, char* _L, int* );
};

// Defined in unsorted/fn_00427382.cpp (0x004277ae).
template<> std::vector< tPoliticalTensionMatrix::tPoliticalTensionVector::tPoliticalTension >::~vector();

// The folded operator* (0x00604259), claimed in tMetaClientPlayerListPanel__tRemoveItem.cpp.
template<> int& tAccessPointer< int, int >::operator*();

// MATCH-ONLY: the cast names the folded Done (0x005f4352) by its one symbol, as
// unsorted/fn_0057F000.cpp does.
template<> inline tAccessPointer<std::vector<int>, tSingleAccessWrapper<std::vector<int> > >::~tAccessPointer()
{
	reinterpret_cast<tAccessPointer_0060422e*>(this)->Done();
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

	tSingleAccessWrapper< std::vector< int > >::iPtr campaign = ( (fn_00582ccb_owner*)field_08 )->fn_00582d40();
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
