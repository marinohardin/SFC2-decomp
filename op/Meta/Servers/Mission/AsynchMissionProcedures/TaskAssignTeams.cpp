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

#include <list>
#include <map>

#include "unsorted/fn_0052e000_tree.h"
#include "unsorted/fn_005717f7_vector.h"
#include "unsorted/fn_0057f84d_map.h"
#include "unsorted/fn_0057f8d2_tree.h"
#include "unsorted/fn_00585781_owner.h"
#include "unsorted/fn_005857a3_owner.h"
#include "unsorted/fn_005857c5_owner.h"
#include "unsorted/fn_0058b243_owner.h"
#include "unsorted/tDistanceToEmpireBase.h"
#include "unsorted/tEmpireEconomicStatus.h"
#include "unsorted/tMatchedMission.h"
#include "unsorted/tMetaMapHex.h"
#include "unsorted/tObject_0042772f.h"
#include "unsorted/tPoliticalTensionMatrix.h"

// MATCH-ONLY: the node insert is specialised in unsorted/tPanelMgr__tClearOnNextClickScene.cpp.
#include "unsorted/fn_0060b19d_insert.h"

// Defined in unsorted/fn_0057F000.cpp (0x0057f8af).
template<> std::map<int, long>::_Pairib std::map<int, long>::insert( const value_type& _X );

// Chooses the race of a team of this kind (the high word of the first argument) among the races in
// the mask: the one with the best mix of political tension and economic status.
// HYPOTHESIS: the meanings above; the last argument is not read. The casts name the classes the
// members' and the folded functions are claimed on.
// HYPOTHESIS: not exact: the original places several locals in other stack slots, and loads the
// candidate through ecx and copies it to edi, where this loads edi and copies that; it also reads
// the candidate back at the end of each branch of the scoring, before it compares the score.
// Tried without getting closer: the candidate as a long, the copy as unsigned, the copy taken
// from the candidate (one register for both), a second local for the chosen race (set after the
// switch or in each branch), and the result and best score declared before the count.
// FUNCTION: STARFLEETOP 0x0057efe0
long tTaskAssignTeams::fn_0057efe0( int32u param_1, int32u param_2, int race )
{
	int32u type = param_1 & 0xffff0000;
	switch( type )
	{
	case 0x10000:
		break;
	case 0x20000:
	case 0x30000:
		if( ( (tMatchedMission*)( (fn_0057a481_object*)field_0c )->fn_0057a488() )->field_ac != -2 )
			return ( (tMatchedMission*)( (fn_0057a481_object*)field_0c )->fn_0057a488() )->field_ac;
		break;
	case 0x40000:
	case 0x50000:
		if( ( (tMatchedMission*)( (fn_0057a481_object*)field_0c )->fn_0057a488() )->field_b0 != -2 )
			return ( (tMatchedMission*)( (fn_0057a481_object*)field_0c )->fn_0057a488() )->field_b0;
		break;
	case 0x60000:
		break;
	case 0x70000:
		break;
	default:
		{
			nException::tValidationFailed failed( "false", "F:\\Projects\\Taldren\\Projects\\SFC2_5\\Meta\\Servers\\Mission\\AsynchMissionProcedures\\TaskAssignTeams.cpp", 360 );
			failed.ReportException();
		}
		break;
	}

	fn_005430ad_owner* character = (fn_005430ad_owner*)( (fn_0058b243_owner*)field_0c )->fn_0058b243();
	std::vector< tPoliticalTensionMatrix::tPoliticalTensionVector >::iterator position;
	( (nAsyncMissionProcedures::tChooseMission*)field_0c )->fn_0057a272( position );

	fn_005717f7_vector races;
	fn_0057f8d2_tree tensions;
	float unused1 = ( (fn_00586017_owner*)( (fn_00598e8d_owner*)field_08 )->fn_00598e8d() )->fn_0058609e();
	float unused2 = ( (fn_00586017_owner*)( (fn_00598e8d_owner*)field_08 )->fn_00598e8d() )->fn_005860c0();
	float economicFactor = ( (fn_00586017_owner*)( (fn_00598e8d_owner*)field_08 )->fn_00598e8d() )->fn_005860e2();
	float tensionFactor = ( (fn_00586017_owner*)( (fn_00598e8d_owner*)field_08 )->fn_00598e8d() )->fn_00586104();
	// MATCH-ONLY: the pointer to the element's first member steps beside the iterator, so that VC6
	// keeps it, and not the iterator, in a register.
	const int* pKey = (const int*)position->field_0x10.begin();
	std::vector< tPoliticalTensionMatrix::tPoliticalTensionVector::tPoliticalTension >::iterator tension = (std::vector< tPoliticalTensionMatrix::tPoliticalTensionVector::tPoliticalTension >::iterator)pKey;
	if( pKey != (const int*)position->field_0x10.end() )
	{
		pKey += 3;
		do
		{
			if( param_2 & ( 1 << *pKey ) )
			{
				// MATCH-ONLY: keeps the map's insert out of line (0x0057f8af), as the original calls it.
				typedef std::map<int, long> tMap;
				tMap::_Pairib ( tMap::*pInsert )( const tMap::value_type& ) = &tMap::insert;
				fn_0042511e_tree::node* _P = *(fn_0042511e_tree::node**)&( ( (tMap&)tensions ).*pInsert )( *(const tMap::value_type*)&std::pair<const int, float>( *pKey, float() ) );
				*(float*)&_P->mValue = *(const float*)&pKey[2];
				( (tObject_0042772f&)races ).fn_0042772f( *pKey );
			}
			++tension;
			pKey += sizeof( *tension ) / sizeof( *pKey );
		} while( tension != position->field_0x10.end() );
	}

	fn_0057f8d2_tree economics;
	std::list< tEmpireEconomicStatus >& statuses = *(std::list< tEmpireEconomicStatus >*)( (fn_0057a481_object*)field_0c )->fn_0057a496();
	for( std::list< tEmpireEconomicStatus >::iterator status = statuses.begin(); status != statuses.end(); ++status )
	{
		if( param_2 & ( 1 << ( (tDistanceToEmpireBase&)*status ).dc_GetEmpire() ) )
			( (fn_0057f84d_map&)economics ).fn_0057f84d( ( (tDistanceToEmpireBase&)*status ).dc_GetEmpire() ) = (*status).fn_005b681f();
	}

	int count = ( (std::vector< int >&)races ).size();
	if( count > 18 )
		count = 18;
	int i = 0;
	int candidate = ( (std::vector< int >&)races )[0];
	long result = candidate;
	float best = 0.0f;
	float factor = 1.0f;
	float ownFactor = ( (fn_00585781_owner*)( (fn_00598e8d_owner*)field_08 )->fn_00598e8d() )->fn_00585781();
	float neutralFactor = ( (fn_005857a3_owner*)( (fn_00598e8d_owner*)field_08 )->fn_00598e8d() )->fn_005857a3();
	float otherFactor = ( (fn_005857c5_owner*)( (fn_00598e8d_owner*)field_08 )->fn_00598e8d() )->fn_005857c5();
	switch( type )
	{
	case 0x10000:
		result = character->fn_00543495();
		break;
	case 0x20000:
		break;
	case 0x30000:
		factor = tensionFactor;
		break;
	case 0x40000:
		break;
	case 0x50000:
		factor = tensionFactor;
		break;
	case 0x60000:
	case 0x70000:
		factor = 0.0f;
		break;
	default:
		{
			nException::tValidationFailed failed( "false", "F:\\Projects\\Taldren\\Projects\\SFC2_5\\Meta\\Servers\\Mission\\AsynchMissionProcedures\\TaskAssignTeams.cpp", 463 );
			failed.ReportException();
		}
		break;
	}

	int characterRace = character->fn_005434a3();
	int owner = 2;
	for( std::map< int32, float >::iterator it = ( (tMetaMapHex*)( (fn_0057a481_object*)field_0c )->fn_0057a49d() )->fn_0053a2fc().begin();
		 it != ( (tMetaMapHex*)( (fn_0057a481_object*)field_0c )->fn_0057a49d() )->fn_0053a2fc().end(); ( (fn_0052e144_Iterator&)it ).fn_0052e144() )
	{
		if( *(const int32*)&it->second == characterRace )
			owner = 0;
		else if( *(const int32*)&it->second == 0x17 )
			owner = 1;
	}

	if( type != 0x10000 )
	{
		for( ; i < count; i++ )
		{
			int current = ( (std::vector< int >&)races )[i];
			candidate = ( (std::vector< int >&)races )[i];
			float score;
			float value;
			switch( type )
			{
			case 0x20000:
			case 0x30000:
				if( candidate == characterRace )
				{
					score = 0.0f;
					break;
				}
				value = factor * ( (fn_0057f84d_map&)tensions ).fn_0057f84d( candidate );
				score = value + economicFactor * ( (fn_0057f84d_map&)economics ).fn_0057f84d( candidate );
				if( current == 16 )
				{
					switch( owner )
					{
					case 0:
						score = ownFactor;
						break;
					case 1:
						score = neutralFactor;
						break;
					case 2:
						score = otherFactor;
						break;
					}
				}
				if( ( (tMatchedMission*)( (fn_0057a481_object*)field_0c )->fn_0057a488() )->field_b0 == current )
					score = 0.0f;
				break;
			case 0x40000:
			case 0x50000:
				if( candidate == characterRace )
				{
					score = 0.0f;
					break;
				}
			default:
				score = ( 1.0 - ( (fn_0057f84d_map&)tensions ).fn_0057f84d( candidate ) ) * factor + economicFactor * ( (fn_0057f84d_map&)economics ).fn_0057f84d( candidate );
				if( ( (tMatchedMission*)( (fn_0057a481_object*)field_0c )->fn_0057a488() )->field_ac == current )
					score = 0.0f;
				break;
			}
			if( score > best && !( type == 0x70000 && current == characterRace ) )
			{
				best = score;
				result = candidate;
			}
		}
	}
	return result;
}
