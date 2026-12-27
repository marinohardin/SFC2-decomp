// Unit:      unsorted/fn_00581AAF.cpp
// Functions: 0x00581aaf to 0x00581c46, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <algorithm>
#include <string>

#include "Meta/Servers/Mission/AsynchMissionProcedures/tTaskPrepareMatchedMission.h"
#include "unsorted/fn_005430ad_owner.h"
#include "unsorted/fn_0057a481_object.h"
#include "unsorted/fn_0058b243_owner.h"
#include "unsorted/tMissionProfile.h"
#include "unsorted/tServCharacter.h"
#include "unsorted/tTaskAssignTeams.h"

// The copy unsorted/fn_00582000.cpp defines (0x00582926).
namespace std
{
template<> void _Random_shuffle( char* _F, char* _L, int* );
};

// HYPOTHESIS: the owner is unknown; it calls two functions on its own address. The symbol table
// labels both as tID's destructor, but that symbol is 0x006fa430, so they keep their addresses.
class fn_00581aaf_object
{
public:
	void fn_00581aaf();
	void fn_00581eb2();
	void fn_00582480();
};

// FUNCTION: STARFLEETOP 0x00581aaf
void fn_00581aaf_object::fn_00581aaf()
{
	fn_00581eb2();
	fn_00582480();
}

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

// Returns the character's text with its letters shuffled.
// HYPOTHESIS: a member of this class by its place and by its use of the object at +0x10 (see
// fn_00581ac0); the casts name the classes the members' functions are claimed on.
// FUNCTION: STARFLEETOP 0x00581b70
std::string tTaskPrepareMatchedMission::fn_00581b70()
{
	std::string text;
	text += ( (const fn_005430ad_owner*)( (fn_0058b243_owner*)field_10 )->fn_0058b243() )->fn_00543459();
	std::random_shuffle( text.begin(), text.end() );
	return text;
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
