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

#include "Common/Log/LogStream.h"
#include "unsorted/fn_005717f7_vector.h"
#include "unsorted/fn_0057e152_owner.h"
#include "unsorted/fn_0057e160_owner.h"
#include "unsorted/fn_0057e167_owner.h"
#include "unsorted/fn_0058584d_owner.h"
#include "unsorted/fn_00585868_owner.h"
#include "unsorted/fn_00585883_owner.h"
#include "unsorted/fn_0058589e_owner.h"
#include "unsorted/fn_005858b9_owner.h"
#include "unsorted/fn_005858d4_owner.h"
#include "unsorted/fn_005858ef_owner.h"
#include "unsorted/fn_0058590a_owner.h"
#include "unsorted/fn_00585925_owner.h"
#include "unsorted/fn_00585940_owner.h"
#include "unsorted/fn_0058595b_owner.h"
#include "unsorted/fn_00585976_owner.h"
#include "unsorted/fn_00585991_owner.h"
#include "unsorted/fn_005859ac_owner.h"
#include "unsorted/fn_005859c7_owner.h"
#include "unsorted/fn_005859e2_owner.h"
#include "unsorted/fn_00585a9f_owner.h"
#include "unsorted/fn_00585aba_owner.h"
#include "unsorted/fn_00585adc_owner.h"
#include "unsorted/fn_00585afe_owner.h"
#include "unsorted/fn_00585b20_owner.h"
#include "unsorted/fn_0058195b_vector.h"
#include "unsorted/fn_00586017_owner.h"
#include "unsorted/tMetaLocationSpec.h"
#include "unsorted/tMetaMapControl.h"
#include "unsorted/tPoliticalTensionMatrix.h"

// The string inserter, defined in unsorted/fn_00404000.cpp.
std::ostream& __cdecl fn_00404e8a( std::ostream& os, const std::string& str );

// The find of a std::map< long, float >, claimed in unsorted/tMetaMapHex.cpp (0x0053aa7a).
typedef std::map< long, float >::_Imp fn_0053aa7a_tree;
template<> fn_0053aa7a_tree::iterator fn_0053aa7a_tree::find( const long& _Kv );

// Defined in unsorted/fn_00581000.cpp.
int __stdcall fn_0058173f( int32 flags, int32 mask );
int __stdcall fn_005817a8( int8u flags, int32 mask );

// HYPOTHESIS: scores each mission for the matched character by four weighted parts: how recently it
// was played, who holds the hex, what the hex contains, and the character's ships against the
// first team whose slot is of kind 2.
// MATCH-ONLY: the score lists are declared as fn_005717f7_vector for the name of their destructor;
// the other casts name the classes the settings' accessors and the folded functions are claimed on.
// Not claimed yet: this is 0x00580deb. All that differs is two loads of this into ecx: the original
// calls 0x0058173f and 0x005817a8 as members of this class, and they are claimed as free __stdcall
// functions. With both declared as members and defined so, every byte agrees.
bool tTaskDetermineMissionList::fn_00580deb( int param_1, std::vector<int>& scores )
{
    const tServCharacter* character = (const tServCharacter*)&( (tMetaMapNormalHex*)field_0c )->fn_005e488e();
    int count = field_10.size();
    if( count < 1 )
    {
        fn_00404e8a( nLog::info, *(const std::string*)( (fn_0057e167_owner*)field_0c )->fn_0057e167() ) << "No missions to select from to match this character" << nLog::report;
        return false;
    }

    fn_005717f7_vector whoScores;
    ( (std::vector<fn_0058195b_elem*>&)whoScores ).assign( count, 0 );
    fn_005717f7_vector objectScores;
    ( (std::vector<fn_0058195b_elem*>&)objectScores ).assign( count, 0 );
    fn_005717f7_vector shipScores;
    ( (std::vector<fn_0058195b_elem*>&)shipScores ).assign( count, 0 );

    float highTension = ( (fn_00586017_owner*)( (fn_00598e8d_owner*)field_08 )->fn_00598e8d() )->fn_005860c0();
    float lowTension = ( (fn_00586017_owner*)( (fn_00598e8d_owner*)field_08 )->fn_00598e8d() )->fn_0058609e();
    int whoAny = ( (fn_0058589e_owner*)( (fn_00598e8d_owner*)field_08 )->fn_00598e8d() )->fn_0058589e();
    int ownBit1 = ( (fn_005858b9_owner*)( (fn_00598e8d_owner*)field_08 )->fn_00598e8d() )->fn_005858b9();
    int lowBit1 = ( (fn_005858d4_owner*)( (fn_00598e8d_owner*)field_08 )->fn_00598e8d() )->fn_005858d4();
    int middleBit1 = ( (fn_005858ef_owner*)( (fn_00598e8d_owner*)field_08 )->fn_00598e8d() )->fn_005858ef();
    int highBit1 = ( (fn_0058590a_owner*)( (fn_00598e8d_owner*)field_08 )->fn_00598e8d() )->fn_0058590a();
    int ownBit2 = ( (fn_00585925_owner*)( (fn_00598e8d_owner*)field_08 )->fn_00598e8d() )->fn_00585925();
    int lowBit2 = ( (fn_00585940_owner*)( (fn_00598e8d_owner*)field_08 )->fn_00598e8d() )->fn_00585940();
    int middleBit2 = ( (fn_0058595b_owner*)( (fn_00598e8d_owner*)field_08 )->fn_00598e8d() )->fn_0058595b();
    int highBit2 = ( (fn_00585976_owner*)( (fn_00598e8d_owner*)field_08 )->fn_00598e8d() )->fn_00585976();
    int ownBit4 = ( (fn_00585991_owner*)( (fn_00598e8d_owner*)field_08 )->fn_00598e8d() )->fn_00585991();
    int lowBit4 = ( (fn_005859ac_owner*)( (fn_00598e8d_owner*)field_08 )->fn_00598e8d() )->fn_005859ac();
    int middleBit4 = ( (fn_005859c7_owner*)( (fn_00598e8d_owner*)field_08 )->fn_00598e8d() )->fn_005859c7();
    int highBit4 = ( (fn_005859e2_owner*)( (fn_00598e8d_owner*)field_08 )->fn_00598e8d() )->fn_005859e2();
    int planetWeight = ( (fn_0058584d_owner*)( (fn_00598e8d_owner*)field_08 )->fn_00598e8d() )->fn_0058584d();
    int baseWeight = ( (fn_00585868_owner*)( (fn_00598e8d_owner*)field_08 )->fn_00598e8d() )->fn_00585868();
    int terrainWeight = ( (fn_00585883_owner*)( (fn_00598e8d_owner*)field_08 )->fn_00598e8d() )->fn_00585883();
    int inBPV = ( (fn_005859fd_owner*)( (fn_00598e8d_owner*)field_08 )->fn_00598e8d() )->fn_005859fd();
    int underBPV = ( (fn_00585a18_owner*)( (fn_00598e8d_owner*)field_08 )->fn_00598e8d() )->fn_00585a18();
    int overBPV = ( (fn_00585a33_owner*)( (fn_00598e8d_owner*)field_08 )->fn_00598e8d() )->fn_00585a33();
    int inCount = ( (fn_00585a4e_owner*)( (fn_00598e8d_owner*)field_08 )->fn_00598e8d() )->fn_00585a4e();
    int underCount = ( (fn_00585a69_owner*)( (fn_00598e8d_owner*)field_08 )->fn_00598e8d() )->fn_00585a69();
    int overCount = ( (fn_00585a84_owner*)( (fn_00598e8d_owner*)field_08 )->fn_00598e8d() )->fn_00585a84();
    int special = ( (fn_00585a9f_owner*)( (fn_00598e8d_owner*)field_08 )->fn_00598e8d() )->fn_00585a9f();

    int index = 0;
    for( std::vector<tMissionProfile::tMissionInfo>::iterator i = field_10.begin(); i != field_10.end(); ++i )
    {
        ( (std::vector<int>&)shipScores )[index] = 0;
        std::vector<tTeamInfo>::iterator team = i->field_10.begin();
        while( team->field_60.field_0x10 != 2 && team != i->field_10.end() )
            ++team;
        if( team != i->field_10.end() )
        {
            int ships = 0;
            int bpv = 0;
            for( std::vector<fn_005419e4_entry>::const_iterator ship = ( (const std::vector<fn_005419e4_entry>&)*(tAccessPointer<int, int>&)( (fn_005430ad_owner*)character )->fn_005434f7() ).begin();
                 ship != ( (const std::vector<fn_005419e4_entry>&)*(tAccessPointer<int, int>&)( (fn_005430ad_owner*)character )->fn_005434f7() ).end(); ++ship )
            {
                bpv += fn_005c7fb7( (tCurrentTime*)ship );
                ++ships;
            }

            if( ships >= team->field_1c.field_0xc && team->field_1c.field_0xc <= team->field_1c.field_0x10 )
                ( (std::vector<int>&)shipScores )[index] += inCount;
            else if( ships >= team->field_1c.field_0xc )
                ( (std::vector<int>&)shipScores )[index] += overCount;
            else
                ( (std::vector<int>&)shipScores )[index] += underCount;

            int minBPV = 0;
            int maxBPV = 0;
            for( std::vector<tShipStrength>::iterator strength = team->field_1c.field_0x14.begin(); strength != team->field_1c.field_0x14.end(); ++strength )
            {
                minBPV += strength->fMinBPV;
                maxBPV += strength->fMaxBPV;
            }

            if( bpv >= minBPV )
            {
                if( bpv <= maxBPV )
                    ( (std::vector<int>&)shipScores )[index] += inBPV;
                else
                    ( (std::vector<int>&)shipScores )[index] += overBPV;
            }
            else
                ( (std::vector<int>&)shipScores )[index] += underBPV;
        }

        ( (std::vector<int>&)whoScores )[index] = 0;
        // HYPOTHESIS: the mission's location, in the part of its record not laid out yet.
        tMetaLocationSpec location( *(const tMetaLocationSpec*)( (const char*)i->field_0c + 0x4c ) );
        tMetaMapHex* hex = (tMetaMapHex*)( (fn_0057e160_owner*)field_0c )->fn_0057e160();
        {
            int empire = *(const int32*)&hex->fn_0053a2fc().find( 0 )->second;
            int cartel = *(const int32*)&hex->fn_0053a2fc().find( 1 )->second;
            int race = ( (fn_005430ad_owner*)character )->fn_005434a3();
            if( empire != race && cartel != race )
            {
                tPoliticalTensionMatrix::tPoliticalTensionVector::tPoliticalTension tension;
                float value = highTension;
                if( empire != 23 )
                {
                    ( (tPoliticalTensionMatrix*)( (fn_0057e152_owner*)field_0c )->fn_0057e152() )->fn_0053b478( race, empire, tension );
                    value = tension.field_0x14;
                }
                if( location.fLocationWhoHexFlags & 1 )
                {
                    if( value >= highTension )
                        ( (std::vector<int>&)whoScores )[index] += highBit1;
                    else if( value >= lowTension )
                        ( (std::vector<int>&)whoScores )[index] += middleBit1;
                    else
                        ( (std::vector<int>&)whoScores )[index] += lowBit1;
                }
                else if( location.fLocationWhoHexFlags & 2 )
                {
                    if( value >= highTension )
                        ( (std::vector<int>&)whoScores )[index] += highBit2;
                    else if( value >= lowTension )
                        ( (std::vector<int>&)whoScores )[index] += middleBit2;
                    else
                        ( (std::vector<int>&)whoScores )[index] += lowBit2;
                }
                else if( location.fLocationWhoHexFlags & 4 )
                {
                    if( value <= lowTension )
                        ( (std::vector<int>&)whoScores )[index] += lowBit4;
                    else if( value <= highTension )
                        ( (std::vector<int>&)whoScores )[index] += middleBit4;
                    else
                        ( (std::vector<int>&)whoScores )[index] += highBit4;
                }
            }
            else
            {
                if( location.fLocationWhoHexFlags & 1 )
                    ( (std::vector<int>&)whoScores )[index] += ownBit1;
                else if( location.fLocationWhoHexFlags & 2 )
                    ( (std::vector<int>&)whoScores )[index] += ownBit2;
                else if( location.fLocationWhoHexFlags & 4 )
                    ( (std::vector<int>&)whoScores )[index] += ownBit4;
            }
        }
        // The inner tests can never hold after the outer one, as in the original.
        if( !( location.fLocationWhoHexFlags & 0xfff ) )
        {
            if( location.fLocationWhoHexFlags & 0x008 )
                ( (std::vector<int>&)whoScores )[index] += whoAny;
            else if( location.fLocationWhoHexFlags & 0x010 )
                ( (std::vector<int>&)whoScores )[index] += whoAny;
            else if( location.fLocationWhoHexFlags & 0x020 )
                ( (std::vector<int>&)whoScores )[index] += whoAny;
            else if( location.fLocationWhoHexFlags & 0x040 )
                ( (std::vector<int>&)whoScores )[index] += whoAny;
            else if( location.fLocationWhoHexFlags & 0x080 )
                ( (std::vector<int>&)whoScores )[index] += whoAny;
            else if( location.fLocationWhoHexFlags & 0x100 )
                ( (std::vector<int>&)whoScores )[index] += whoAny;
            else if( location.fLocationWhoHexFlags & 0x200 )
                ( (std::vector<int>&)whoScores )[index] += whoAny;
            else if( location.fLocationWhoHexFlags & 0x400 )
                ( (std::vector<int>&)whoScores )[index] += whoAny;
            else if( location.fLocationWhoHexFlags & 0x800 )
                ( (std::vector<int>&)whoScores )[index] += whoAny;
        }

        ( (std::vector<int>&)objectScores )[index] = 0;
        int32 objectFlags = location.fLocationObjectFlags;
        int terrain = fn_005816bc( hex->fn_0053a31c(), objectFlags );
        int planet = fn_0058173f( hex->fn_0053a33c(), objectFlags ) * planetWeight;
        terrain *= terrainWeight;
        int base = fn_005817a8( hex->fn_0053a35c(), objectFlags ) * baseWeight;
        ( (std::vector<int>&)objectScores )[index] = terrain + planet + base;

        // HYPOTHESIS: the mission's flags, in the part of its record not laid out yet.
        if( *(const int*)( (const char*)i->field_0c + 0xd4 ) & 2 )
        {
            if( ( (const fn_005430ad_owner*)character )->fn_00543294() )
            {
                int empire = *(const int32*)&hex->fn_0053a2fc().find( 0 )->second;
                int cartel = *(const int32*)&hex->fn_0053a2fc().find( 1 )->second;
                int race = ( (fn_005430ad_owner*)character )->fn_005434a3();
                if( empire == race || cartel == race )
                    ( (std::vector<int>&)shipScores )[index] += special;
                else
                    ( (std::vector<int>&)shipScores )[index] -= special;
            }
            else
                ( (std::vector<int>&)shipScores )[index] -= special;
        }
        ++index;
    }

    fn_005717f7_vector playedScores;
    ( (std::vector<fn_0058195b_elem*>&)playedScores ).assign( count, 0 );
    fn_00581813( *character, (std::vector<int>&)playedScores );

    float playedWeight = ( (fn_00585aba_owner*)( (fn_00598e8d_owner*)field_08 )->fn_00598e8d() )->fn_00585aba();
    float whoWeight = ( (fn_00585adc_owner*)( (fn_00598e8d_owner*)field_08 )->fn_00598e8d() )->fn_00585adc();
    float objectWeight = ( (fn_00585afe_owner*)( (fn_00598e8d_owner*)field_08 )->fn_00598e8d() )->fn_00585afe();
    float shipWeight = ( (fn_00585b20_owner*)( (fn_00598e8d_owner*)field_08 )->fn_00598e8d() )->fn_00585b20();
    for( int j = 0; j < count; ++j )
    {
        int played = ( (std::vector<int>&)playedScores )[j] * playedWeight;
        int who = ( (std::vector<int>&)whoScores )[j] * whoWeight;
        int object = ( (std::vector<int>&)objectScores )[j] * objectWeight;
        int ship = ( (std::vector<int>&)shipScores )[j] * shipWeight;
        int total = played + who + object + ship;
        scores[j] = total;
    }
    return true;
}
