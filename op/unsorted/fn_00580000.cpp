// Unit:      unsorted/fn_00580000.cpp
// Functions: 0x005809c7 to 0x00580deb, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#include <vector>

// It brings windows.h in before tDateAndTime, whose GetCurrentTime its macro renames.
#include "Common/Thread/Optex.h"
#include "Common/Thread/AccessPointer.h"
#include "Meta/Servers/Mission/AsynchMissionProcedures/TaskDetermineMissionList.h"
#include "unsorted/fn_0053f25c_owner.h"
#include "unsorted/fn_005430ad_owner.h"
#include "unsorted/fn_005856fd_owner.h"
#include "unsorted/fn_005857e7_owner.h"
#include "unsorted/fn_005859fd_owner.h"
#include "unsorted/fn_00585a18_owner.h"
#include "unsorted/fn_00585a33_owner.h"
#include "unsorted/fn_00585a4e_owner.h"
#include "unsorted/fn_00585a69_owner.h"
#include "unsorted/fn_00585a84_owner.h"
#include "unsorted/fn_00598e8d_owner.h"
#include "unsorted/fn_005e89fd_layout.h"
#include "unsorted/tCharacterScore.h"
#include "unsorted/tCurrentTime.h"
#include "unsorted/tServCharacter.h"

// Defined in unsorted/fn_00540000.cpp (0x00540f6d).
template<> void std::vector< tCharacterScore >::push_back( const tCharacterScore& _X );

// The folded operator* (0x00604259), claimed in tMetaClientPlayerListPanel__tRemoveItem.cpp.
template<> int& tAccessPointer< int, int >::operator*();

// Defined in unsorted/fn_005C7EAC.cpp; it reads the long at +0x1c.
long __fastcall fn_005c7fb7( tCurrentTime* param_1 );

// FUNCTION: STARFLEETOP 0x005809c7
void tTaskDetermineMissionList::fn_005809c7( std::vector<int>& scores )
{
    int index = 0;
    for( std::vector<tMissionProfile::tMissionInfo>::iterator i = field_10.begin(); i != field_10.end(); i++, index++ )
    {
        int highest = 0;
        std::vector<tTeamInfo>& teams = i->field_10;
        for( std::vector<tTeamInfo>::iterator team = teams.begin(); team != teams.end() && highest >= 0; team++ )
        {
            if( !team->field_40.empty() )
            {
                for( std::vector<tCharacterScore>::iterator score = team->field_40.begin(); score != team->field_40.end(); score++ )
                {
                    if( score->m_0c < 0 )
                    {
                        highest = -1;
                        break;
                    }
                    if( score->m_0c > highest )
                        highest = score->m_0c;
                }
            }
        }
        scores[index] = highest;
    }
}

// HYPOTHESIS: scores every character for every team of every mission. field_04 is the class of the
// accessors at 0x0053f25c, whose elements at +0x6c are tServCharacters; the other casts name the
// classes the settings' accessors are claimed on.
// FUNCTION: STARFLEETOP 0x00580a5d
void tTaskDetermineMissionList::fn_00580a5d( int param_1, std::vector<int>& scores )
{
    long setting = ( (fn_005856fd_owner*)( (fn_00598e8d_owner*)field_08 )->fn_00598e8d() )->fn_005856fd();
    for( std::vector<tMissionProfile::tMissionInfo>::iterator i = field_10.begin(); i != field_10.end(); ++i )
    {
        // HYPOTHESIS: the mission's flags, in the part of its record not laid out yet.
        int flags = *(const int*)( (const char*)i->field_0c + 0xd4 );
        bool flag20 = false;
        if( flags & 0x20 )
            flag20 = true;
        bool flag40 = false;
        if( flags & 0x40 )
            flag40 = true;
        for( std::vector<tServCharacter>::iterator character = ( (std::vector<tServCharacter>*)( (fn_0053f25c_owner*)field_04 )->fn_0053f264() )->begin();
             character != ( (std::vector<tServCharacter>*)( (fn_0053f25c_owner*)field_04 )->fn_0053f264() )->end(); ++character )
        {
            for( std::vector<tTeamInfo>::iterator team = i->field_10.begin(); team != i->field_10.end(); ++team )
            {
                tCharacterScore score;
                score.m_10 = character->GetID();
                score.m_0c = 0;
                if( !character->fn_0054340c() || setting )
                {
                    int value = fn_00580722( character, team );
                    if( value != 0 )
                    {
                        score.m_0c += value;
                        value = fn_00580bd2( character, team, flag20, flag40 );
                        if( value <= 0 )
                            score.m_0c = value;
                        else
                            score.m_0c += value;
                    }
                }
                team->field_40.push_back( score );
            }
        }
    }
    fn_005809c7( scores );
}

// HYPOTHESIS: the character's ship caches against the team's tStrength: their number, their total
// BPV, and whether both have a base or a planet. The casts name the classes the settings' accessors
// and the folded functions are claimed on; the ship caches' values at +0x1c and +0x20 are taken for
// the BPV and the class type.
// FUNCTION: STARFLEETOP 0x00580bd2
int tTaskDetermineMissionList::fn_00580bd2( tServCharacter* character, std::vector<tTeamInfo>::iterator& team, bool param_3, bool param_4 )
{
    int inBPV = ( (fn_005859fd_owner*)( (fn_00598e8d_owner*)field_08 )->fn_00598e8d() )->fn_005859fd();
    int underBPV = ( (fn_00585a18_owner*)( (fn_00598e8d_owner*)field_08 )->fn_00598e8d() )->fn_00585a18();
    int overBPV = ( (fn_00585a33_owner*)( (fn_00598e8d_owner*)field_08 )->fn_00598e8d() )->fn_00585a33();
    int inCount = ( (fn_00585a4e_owner*)( (fn_00598e8d_owner*)field_08 )->fn_00598e8d() )->fn_00585a4e();
    int underCount = ( (fn_00585a69_owner*)( (fn_00598e8d_owner*)field_08 )->fn_00598e8d() )->fn_00585a69();
    int overCount = ( (fn_00585a84_owner*)( (fn_00598e8d_owner*)field_08 )->fn_00598e8d() )->fn_00585a84();
    int special = ( (fn_005857e7_owner*)( (fn_00598e8d_owner*)field_08 )->fn_00598e8d() )->fn_005857e7();

    bool hasBase = false;
    bool hasPlanet = false;
    int count = 0;
    int bpv = 0;
    for( std::vector<fn_005419e4_entry>::const_iterator ship = ( (const std::vector<fn_005419e4_entry>&)*(tAccessPointer<int, int>&)( (fn_005430ad_owner*)character )->fn_005434f7() ).begin();
         ship != ( (const std::vector<fn_005419e4_entry>&)*(tAccessPointer<int, int>&)( (fn_005430ad_owner*)character )->fn_005434f7() ).end(); ++ship )
    {
        bpv += fn_005c7fb7( (tCurrentTime*)ship );
        int classType = ( (fn_005e89fd_layout*)ship )->fn_005e8f29();
        if( classType == kClassPlanets )
            hasPlanet = true;
        if( classType >= kClassFirstBase && classType <= kClassLastBase )
            hasBase = true;
        ++count;
    }

    int score;
    if( count >= team->field_1c.field_0xc && team->field_1c.field_0xc <= team->field_1c.field_0x10 )
        score = inCount;
    else
        score = count >= team->field_1c.field_0xc ? overCount : underCount;

    bool needsBase = false;
    int minBPV = 0;
    int maxBPV = 0;
    bool needsPlanet = false;
    for( std::vector<tShipStrength>::iterator strength = team->field_1c.field_0x14.begin(); strength != team->field_1c.field_0x14.end(); ++strength )
    {
        if( strength->fMinClass >= kClassFirstBase && strength->fMinClass <= kClassLastBase )
            needsBase = true;
        if( strength->fMinClass == kClassPlanets )
            needsPlanet = true;
        minBPV += strength->fMinBPV;
        maxBPV += strength->fMaxBPV;
    }

    if( score >= 0 )
    {
        if( bpv >= minBPV )
        {
            if( bpv <= maxBPV )
                score += inBPV;
            else
                score += overBPV;
        }
        else
            score += underBPV;
    }

    if( needsBase )
    {
        if( hasBase )
            score += special;
        else
            score = -special;
    }
    else if( param_3 && hasBase )
        score = 0;

    if( needsPlanet )
    {
        if( hasPlanet )
            score += special;
        else
            score = -special;
    }
    else if( param_4 && hasPlanet )
        score = 0;

    return score;
}
