// Unit:      Meta/Servers/Mission/AsynchMissionProcedures/TaskAssignTeams.cpp
// Functions: 0x0057ecda to 0x0057efe0, 3 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   game-release (harness/units.json)

#include <stdlib.h>
#include <vector>

#include "Common/Exceptions/Validate.h"
#include "Common/Thread/AccessPointer.h"
#include "Meta/Servers/Mission/AsynchMissionProcedures/tTaskPrepareMatchedMission.h"
#include "unsorted/fn_00488e86_owner.h"
#include "unsorted/fn_0053ec2d_Object.h"
#include "unsorted/fn_0053f25c_owner.h"
#include "unsorted/fn_005430ad_owner.h"
#include "unsorted/fn_0057a481_object.h"
#include "unsorted/fn_0057f820_vector.h"
#include "unsorted/fn_00586017_owner.h"
#include "unsorted/fn_00598e8d_owner.h"
#include "unsorted/nAsyncMissionProcedures__tChooseMission.h"
#include "unsorted/tMissionProfile.h"
#include "unsorted/tServCharacter.h"
#include "unsorted/tTaskAssignTeams.h"

// The original reports this file under its full source path; a #line directive cannot carry it
// (the compiler's listing step fails on a file it cannot open), so the macro names it itself.
#undef validate
#define validate( expr )											\
	if( !(expr) )													\
	{																\
		nException::tValidationFailed failed( #expr, "F:\\Projects\\Taldren\\Projects\\SFC2_5\\Meta\\Servers\\Mission\\AsynchMissionProcedures\\TaskAssignTeams.cpp", __LINE__ );	\
		failed.ReportException();											\
	}

// The folded operator* (0x00604259), claimed in tMetaClientPlayerListPanel__tRemoveItem.cpp.
template<> int& tAccessPointer< int, int >::operator*();

// Defined in unsorted/fn_00540000.cpp (0x00540f6d).
template<> void std::vector< tCharacterScore >::push_back( const tCharacterScore& _X );

// MATCH-ONLY: the original's is the library's own destructor, folded with the one at 0x0045275f;
// the cast calls it by its claimed name, as ChooseMissionRequest.h does.
template<> inline std::vector< tCharacterScore >::~vector()
{
	( (fn_0045275f_vector*)this )->fn_0045275f_vector::~fn_0045275f_vector();
}

// HYPOTHESIS: gives each team whose slot is of kind 1 to the character with the best score that
// is not in the list, if that reaches the server's minimum; a slot left without one goes, by the
// team's chance at +0x10, on the list at +0x4e8 of the object at +0x0c. The casts name the classes
// the members' functions are claimed on.
// FUNCTION: STARFLEETOP 0x0057ecda
void tTaskAssignTeams::fn_0057ecda( std::vector< nDatabase::tID >& ids )
{
	tMissionProfile* profile = (tMissionProfile*)( (fn_0057a481_object*)field_0c )->fn_0057a481();
	for( std::vector< tTeamInfo >::iterator team = profile->field_0c.field_10.begin(); team != profile->field_0c.field_10.end(); ++team )
	{
		int slot = team->field_60.field_0xc;
		bool found = false;
		std::vector< tCharacterScore >& thisSlotsVectorOfScores = team->field_40;
		std::vector< tCharacterScore >::iterator selectedCharacter = thisSlotsVectorOfScores.end();
		if( team->field_60.field_0x10 == 1 )
		{
			int count = thisSlotsVectorOfScores.size();
			if( count >= 0 && ( (fn_00586017_owner*)( (fn_00598e8d_owner*)field_08 )->fn_00598e8d() )->fn_00586017() == 0 )
			{
				long best = 0;
				for( std::vector< tCharacterScore >::iterator score = thisSlotsVectorOfScores.begin(); score != thisSlotsVectorOfScores.end(); ++score )
				{
					if( score->m_0c > best && !fn_0057eca4( *score, ids ) )
					{
						selectedCharacter = score;
						best = score->m_0c;
						if( best >= ( (fn_00586017_owner*)( (fn_00598e8d_owner*)field_08 )->fn_00598e8d() )->fn_00586032() )
							found = true;
					}
				}
			}

			if( !found )
			{
				if( rand() * ( 1.0f / RAND_MAX ) < team->field_10 )
				{
					fn_0053ec2d_Object openSlot( slot, true );
					( (fn_00488e86_owner*)( (fn_0057a481_object*)field_0c )->fn_0057a48f() )->fn_00488e86( (int)&openSlot );
				}
			}
			else
			{
#line 259
				validate( selectedCharacter != thisSlotsVectorOfScores.end() );
#line 92
				nDatabase::tID characterID = selectedCharacter->m_10;
				tServCharacter* character = ( (nAsyncMissionProcedures::tChooseMission*)field_0c )->fn_0057a3c5( characterID );
				if( character != NULL )
				{
					fn_0057eec5( character, team, profile->field_0c.field_10 );
					if( character->fn_0054340c() )
						( (fn_0053f25c_owner*)field_04 )->fn_0053f2d6( ( (fn_0053f25c_owner*)field_04 )->fn_0053f26c() + 1 );
				}
			}
		}
	}
}

// HYPOTHESIS: puts the character in the team's slot, prepares the mission for it, and takes its
// scores out of every team's list. The casts name the classes the members' and the folded
// functions are claimed on.
// FUNCTION: STARFLEETOP 0x0057eec5
void tTaskAssignTeams::fn_0057eec5( tServCharacter* character, tTeamInfo* team, std::vector< tTeamInfo >& teams )
{
	team->field_60.fn_00541499( character );

	int32u mask = team->field_14 & 0xffff0000;
	tTaskPrepareMatchedMission prepare( field_08, field_04, 0, field_0c );
	prepare.fn_00582842( mask, ( (fn_005430ad_owner*)character )->fn_005434a3() );

	fn_0042c709_ptr ships = ( (fn_005430ad_owner*)character )->fn_005434f7();
	*(tAccessPointer< int, int >&)ships;

	for( std::vector< tTeamInfo >::iterator other = teams.begin(); other != teams.end(); ++other )
	{
		std::vector< tCharacterScore > scores;
		for( std::vector< tCharacterScore >::iterator score = other->field_40.begin(); score != other->field_40.end(); ++score )
		{
			if( character->GetID() != score->m_10 )
				scores.push_back( *score );
		}
		( (fn_0057f820_vector&)other->field_40 ).fn_0057f820( (fn_0057f820_vector&)scores );
	}
}
