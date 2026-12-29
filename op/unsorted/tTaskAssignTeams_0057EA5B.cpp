// Unit:      unsorted/tTaskAssignTeams_0057EA5B.cpp
// Functions: 0x0057ea5b to 0x0057eca4, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tTaskAssignTeams.h"
#include "unsorted/fn_00488e86_owner.h"
#include "unsorted/fn_0053ec2d_Object.h"
#include "unsorted/fn_0053f25c_owner.h"
#include "unsorted/fn_0057a481_object.h"
#include "unsorted/fn_00586017_owner.h"
#include "unsorted/fn_00598e8d_owner.h"
#include "unsorted/tMissionProfile.h"
#include "unsorted/tServCharacter.h"
#include "unsorted/fn_0058b243_owner.h"
#include "Common/Log/LogStream.h"
#include "Switch/AsyncProcedure.h"

std::ostream& __cdecl fn_00404e8a( std::ostream& os, const std::string& str );

// FUNCTION: STARFLEETOP 0x0057ea5b
void tTaskAssignTeams::fn_0057ea5b()
{
	std::vector< nDatabase::tID > ids;
	fn_0057eab3();
	fn_0057eb36( ids );
	fn_0057ecda( ids );
}

// Gives the mission's primary team (the first whose slot is of kind 2) to the character the
// mission is chosen for, and counts it.
// HYPOTHESIS: the object at +0x0c is the tChooseMission procedure (its members' offsets agree); the
// casts name the classes the members' functions are claimed on.
// FUNCTION: STARFLEETOP 0x0057eab3
void tTaskAssignTeams::fn_0057eab3()
{
	tMissionProfile* profile = (tMissionProfile*)( (fn_0057a481_object*)field_0c )->fn_0057a481();
	std::vector< tTeamInfo >::iterator team = profile->field_0c.field_10.begin();
	for( ; team != profile->field_0c.field_10.end(); ++team )
	{
		if( team->field_60.field_0x10 == 2 )
			break;
	}

	if( team == profile->field_0c.field_10.end() )
	{
		fn_00404e8a( nLog::error, *(const std::string*)( (fn_0057a481_object*)field_0c )->fn_0057a4a4() ) << "AssignPrimaryTeamToSlot() has a potential mission with no PrimaryTeam" << nLog::report;
		( (nSwitch::tAsyncProcedure*)field_0c )->vfunction3();
		return;
	}

	fn_0057eec5( (tServCharacter*)( (fn_0058b243_owner*)field_0c )->fn_0058b243(), team, profile->field_0c.field_10 );
	( (fn_0053f25c_owner*)field_04 )->fn_0053f2d6( ( (fn_0053f25c_owner*)field_04 )->fn_0053f26c() + 1 );
}

// HYPOTHESIS: gives the first team whose slot is of kind 3 to the character with the best score,
// if that reaches the server's minimum; a slot left without one goes on the list at +0x4e8 of
// the object at +0x0c. The casts name the classes the members' functions are claimed on.
// FUNCTION: STARFLEETOP 0x0057eb36
void tTaskAssignTeams::fn_0057eb36( std::vector< nDatabase::tID >& ids )
{
	tMissionProfile* profile = (tMissionProfile*)( (fn_0057a481_object*)field_0c )->fn_0057a481();
	for( std::vector< tTeamInfo >::iterator team = profile->field_0c.field_10.begin(); team != profile->field_0c.field_10.end(); ++team )
	{
		if( team->field_60.field_0x10 != 3 )
			continue;

		int slot = team->field_60.field_0xc;
		if( slot == -1 )
			return;

		bool open = true;
		std::vector< tCharacterScore >& scores = team->field_40;
		if( scores.size() > 0 )
		{
			long best = 0;
			std::vector< tCharacterScore >::iterator winner = scores.end();
			for( std::vector< tCharacterScore >::iterator score = scores.begin(); score != scores.end(); ++score )
			{
				if( score->m_0c > best )
				{
					winner = score;
					best = score->m_0c;
				}
			}

			if( winner != scores.end() && best >= ( (fn_00586017_owner*)( (fn_00598e8d_owner*)field_08 )->fn_00598e8d() )->fn_00586032() )
			{
				nDatabase::tID characterID = winner->m_10;
				tServCharacter* character = ( (fn_0057a481_object*)field_0c )->fn_0057a3c5( characterID );
				if( character != NULL )
				{
					open = false;
					fn_0057eec5( character, team, profile->field_0c.field_10 );
					ids.push_back( characterID );
					if( character->fn_0054340c() )
						( (fn_0053f25c_owner*)field_04 )->fn_0053f2d6( ( (fn_0053f25c_owner*)field_04 )->fn_0053f26c() + 1 );
				}
			}
		}

		if( open )
		{
			fn_0053ec2d_Object openSlot( slot, true );
			( (fn_00488e86_owner*)( (fn_0057a481_object*)field_0c )->fn_0057a48f() )->fn_00488e86( (int)&openSlot );
		}
		return;
	}
}

// FUNCTION: STARFLEETOP 0x0057eca4
bool tTaskAssignTeams::fn_0057eca4( const tCharacterScore& score, const std::vector< nDatabase::tID >& ids )
{
	for( std::vector< nDatabase::tID >::const_iterator id = ids.begin(); id != ids.end(); ++id )
	{
		if( *id == score.m_10 )
			return true;
	}
	return false;
}
