// Unit:      unsorted/fn_00581AAF.cpp
// Functions: 0x00581aaf to 0x00581c46, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Meta/Servers/Mission/AsynchMissionProcedures/tTaskPrepareMatchedMission.h"
#include "unsorted/fn_005430ad_owner.h"
#include "unsorted/fn_0057a481_object.h"
#include "unsorted/tMissionProfile.h"
#include "unsorted/tServCharacter.h"
#include "unsorted/tTaskAssignTeams.h"

// Adds each character to the mission's profile and gives it the team whose slot is its own.
// HYPOTHESIS: the object at +0x10 is the procedure tTaskAssignTeams takes at +0x0c; the casts name
// the classes the members' functions are claimed on.
// FUNCTION: STARFLEETOP 0x00581ac0
void tTaskPrepareMatchedMission::fn_00581ac0( std::vector< tServCharacter >& characters )
{
	tMissionProfile* profile = (tMissionProfile*)( (fn_0057a481_object*)field_10 )->fn_0057a481();
	for( std::vector< tServCharacter >::iterator character = characters.begin(); character != characters.end(); ++character )
	{
		profile->field_54.push_back( character->GetID() );
		for( std::vector< tTeamInfo >::iterator team = profile->field_0c.field_10.begin(); team != profile->field_0c.field_10.end(); ++team )
		{
			if( ( (fn_005430ad_owner*)character )->fn_00543514() == team->field_60.field_0xc )
			{
				tTaskAssignTeams task( field_0c, field_08, field_10, 0 );
				task.fn_0057eec5( character, team, profile->field_0c.field_10 );
				break;
			}
		}
	}
}

// HYPOTHESIS: a free __stdcall function (or a member that does not use this); no caller is
// claimed. Counts the bits set in both masks.
// FUNCTION: STARFLEETOP 0x00581c46
int __stdcall fn_00581c46( unsigned int a, unsigned int b )
{
	int count = 0;
	for( int i = 0; i < 32; i++ )
	{
		unsigned int bit = 1 << i;
		if( ( a & bit ) && ( b & bit ) )
			count++;
	}
	return count;
}
