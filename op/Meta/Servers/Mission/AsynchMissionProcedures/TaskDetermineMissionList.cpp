#include <stdlib.h>
#include <vector>

// It brings windows.h in before tDateAndTime, whose GetCurrentTime its macro renames.
#include "Common/Thread/Optex.h"
#include "Common/Exceptions/Validate.h"
#include "Common/Log/LogStream.h"
#include "Common/Object.h"
#include "unsorted/fn_0053db91_insert.h"

// The class is in unsorted/tMissionMatcherCtlrS.h; empty lines keep the line numbers.
#include "unsorted/tMissionMatcherCtlrS.h"






#include "Meta/Servers/Mission/AsynchMissionProcedures/TaskDetermineMissionList.h"
// The class is in Meta/Servers/Mission/AsynchMissionProcedures/TaskDetermineMissionList.h; empty lines keep the line numbers.
#include "unsorted/C_0052a2b5.h"
#include "unsorted/C_0060e11e.h"
#include "unsorted/fn_0052a2a7_owner.h"
#include "unsorted/fn_0053f25c_owner.h"
#include "unsorted/fn_005430ad_owner.h"
#include "unsorted/fn_0057e159_owner.h"
#include "unsorted/fn_0057e160_owner.h"
#include "unsorted/fn_005717f7_vector.h"
#include "unsorted/fn_0057e167_owner.h"
#include "unsorted/fn_0058195b_vector.h"
#include "unsorted/fn_00582ccb_owner.h"
#include "unsorted/fn_00585e26_owner.h"
#include "unsorted/fn_00585e3e_owner.h"
#include "unsorted/fn_00585e56_owner.h"
#include "unsorted/fn_00585e6e_owner.h"
#include "unsorted/fn_00585e86_owner.h"
#include "unsorted/fn_00585e9e_owner.h"
#include "unsorted/fn_00585eb6_owner.h"
#include "unsorted/fn_00585ece_owner.h"
#include "unsorted/fn_00585ee6_owner.h"
#include "unsorted/fn_00585f05_owner.h"
#include "unsorted/fn_00585f24_owner.h"
#include "unsorted/fn_00585f3f_owner.h"
#include "unsorted/fn_00585f5a_owner.h"
#include "unsorted/fn_00585f75_owner.h"
#include "unsorted/fn_00585f90_owner.h"
#include "unsorted/fn_00585fab_owner.h"
#include "unsorted/fn_00585fc6_owner.h"
#include "unsorted/fn_00586017_owner.h"
#include "unsorted/fn_00598e8d_owner.h"
#include "unsorted/nAsyncMissionProcedures__tMatchCharacter.h"
#include "unsorted/tAccessPointer_0060422e.h"
#include "unsorted/tClientCharacter.h"
#include "unsorted/tMetaMapControl.h"

// The find of a std::map< long, float >, claimed in unsorted/tMetaMapHex.cpp (0x0053aa7a).
#include "unsorted/fn_0053aa7a_find.h"


// Defined in unsorted/fn_00540000.cpp (0x005405eb).
template<> void std::vector< tMissionProfile >::push_back( const tMissionProfile& _X );

// The string inserter, defined in unsorted/fn_00404000.cpp.
std::ostream& __cdecl fn_00404e8a( std::ostream& os, const std::string& str );

// Defined in unsorted/fn_0057FA67.cpp.
#include "unsorted/g_00c38790_Owner.h"

// The folded operator* (0x00604259), claimed in tMetaClientPlayerListPanel__tRemoveItem.cpp.
template<> int& tAccessPointer< int, int >::operator*();

// MATCH-ONLY: the wrapped vector by a name of its own: named as the claim of the pointer's destructor
// (0x0042c75e) names it, VC6 would emit a second, different copy of that destructor here.
struct fn_0042c75e_value;

struct fn_00582d40_owner { tSingleAccessWrapper< fn_0042c75e_value >::iPtr fn_00582d40(); };

// MATCH-ONLY: the cast names the folded Done (0x005f4352) by its one symbol, as
// unsorted/fn_0042C000.cpp does.
template<> inline tAccessPointer<fn_0042c75e_value, tSingleAccessWrapper<fn_0042c75e_value> >::~tAccessPointer()
{
    reinterpret_cast<tAccessPointer_0060422e*>(this)->Done();
}

// FUNCTION: STARFLEETOP 0x0057fb1f
bool tTaskDetermineMissionList::fn_0057fb1f()
{
    const char* const sourcePath = "F:\\Projects\\Taldren\\Projects\\SFC2_5\\Meta\\Servers\\Mission\\AsynchMissionProcedures\\TaskDetermineMissionList.cpp";
    int numProfiles = fn_0057fc4a();
    if (numProfiles < 0)
    {
        nException::tValidationFailed failed("numProfiles >= 0", sourcePath, 48);
        failed.ReportException();
    }
    if (numProfiles > 1)
        numProfiles = rand() % numProfiles + 1;
    if (numProfiles < 0)
    {
        nException::tValidationFailed failed("numProfiles >= 0", sourcePath, 55);
        failed.ReportException();
    }
    field_08->fn_00583110(field_10);
    fn_0057fd15();

    int preferred = fn_00580077();
    if (preferred == -2)
        return false;
    if (preferred == -1)
    {
        preferred = fn_0057ff9c();
        if (preferred == -1)
            preferred = fn_0057fea8();
    }
    if (preferred > -1)
        numProfiles = 1;
    if (numProfiles < 0)
    {
        nException::tValidationFailed failed("numProfiles >= 0", sourcePath, 93);
        failed.ReportException();
    }
    bool selected = false;
    for (int index = 0; index < numProfiles; ++index)
    {
        fn_005801a4();
        if (fn_005802a7(index, preferred))
            selected = true;
        else
            fn_00580266(index);
    }
    return selected;
}

// HYPOTHESIS: the number of missions to offer, a setting for each value of the word 0x0057e159
// reads. The casts name the classes the members' functions are claimed on.
// FUNCTION: STARFLEETOP 0x0057fc4a
int tTaskDetermineMissionList::fn_0057fc4a()
{
    int numProfiles = 0;
    switch( ( (fn_0057e159_owner*)field_0c )->fn_0057e159() )
    {
    case 1:
        numProfiles = ( (fn_00585e26_owner*)( (fn_00598e8d_owner*)field_08 )->fn_00598e8d() )->fn_00585e26();
        break;
    case 0:
        numProfiles = ( (fn_00585e3e_owner*)( (fn_00598e8d_owner*)field_08 )->fn_00598e8d() )->fn_00585e3e();
        break;
    case 2:
        numProfiles = ( (fn_00585e56_owner*)( (fn_00598e8d_owner*)field_08 )->fn_00598e8d() )->fn_00585e56();
        break;
    case 5:
        numProfiles = ( (fn_00585e6e_owner*)( (fn_00598e8d_owner*)field_08 )->fn_00598e8d() )->fn_00585e6e();
        break;
    case 6:
        numProfiles = ( (fn_00585e9e_owner*)( (fn_00598e8d_owner*)field_08 )->fn_00598e8d() )->fn_00585e9e();
        break;
    case 7:
        numProfiles = ( (fn_00585e86_owner*)( (fn_00598e8d_owner*)field_08 )->fn_00598e8d() )->fn_00585e86();
        break;
    case 3:
        numProfiles = ( (fn_00585eb6_owner*)( (fn_00598e8d_owner*)field_08 )->fn_00598e8d() )->fn_00585eb6();
        break;
    case 4:
        numProfiles = ( (fn_00585ece_owner*)( (fn_00598e8d_owner*)field_08 )->fn_00598e8d() )->fn_00585ece();
        break;
    }
    return numProfiles;
}

// FUNCTION: STARFLEETOP 0x0057fd15
void tTaskDetermineMissionList::fn_0057fd15()
{
    const char* const sourcePath = "F:\\Projects\\Taldren\\Projects\\SFC2_5\\Meta\\Servers\\Mission\\AsynchMissionProcedures\\TaskDetermineMissionList.cpp";
    std::vector<tMissionProfile::tMissionInfo>::iterator i = field_10.begin();
    if( i == field_10.end() )
    {
        nException::tValidationFailed failed( "0", sourcePath, 191 );
        failed.ReportException();
        return;
    }
    if( !( i->field_10.size() == 0 ) )
    {
        nException::tValidationFailed failed( "i->fTeamVector.size() == 0", sourcePath, 195 );
        failed.ReportException();
    }
    for( ; i != field_10.end(); ++i )
    {
        // HYPOTHESIS: the casts; the mission's own class is not known.
        const fn_0053d60f_arg* mission = i->field_0c;
        int count = ( (fn_0052a2a7_owner*)mission )->fn_0052a2a7();
        for( int team = 0; team < count; ++team )
        {
            C_0052a2b5* record = ( (C_0060e11e*)mission )->fn_0052a2b5( team );
            if( rand() * ( 1.0f / RAND_MAX ) > record->m_18 )
                continue;
            tTeamInfo info;
            info.field_1c = record->m_28;
            info.field_0c = record->m_24;
            info.field_18 = record->m_50;
            info.field_14 = record->m_4c;
            info.field_10 = record->m_20;
            info.field_50 = record->m_54;
            info.field_60.field_0xc = record->m_14;
            info.field_60.field_0x10 = record->m_1c;
            i->field_10.push_back( info );
        }
    }
}

// HYPOTHESIS: the character is the member 0x005e488e gives the address of; the casts name the
// classes the folded accessors are claimed on.
// FUNCTION: STARFLEETOP 0x0057fea8
int tTaskDetermineMissionList::fn_0057fea8()
{
    long chance = ( (fn_0053f25c_owner*)&( (tMetaMapNormalHex*)field_0c )->fn_005e488e() )->fn_0053f27a();
    std::string name( "" );
    if( chance > 0 && rand() % ( (fn_00586017_owner*)( (fn_00598e8d_owner*)field_08 )->fn_00598e8d() )->fn_0058604d() <= chance )
        name = ( (const fn_005430ad_owner*)&( (tMetaMapNormalHex*)field_0c )->fn_005e488e() )->fn_00543587();
    return fn_00580146( name );
}

// HYPOTHESIS: the campaign's own mission, offered once the character's count at +0x138 reaches the
// campaign's; the comparison is unsigned. The casts name the classes the folded functions are
// claimed on.
// FUNCTION: STARFLEETOP 0x0057ff9c
int tTaskDetermineMissionList::fn_0057ff9c()
{
    tSingleAccessWrapper< fn_0042c75e_value >::iPtr campaign = ( (fn_00582d40_owner*)field_08 )->fn_00582d40();
    const tPoint* character = &( (tMetaMapNormalHex*)field_0c )->fn_005e488e();
    int index = -1;
    if( (unsigned int)( (const tObject_00543551*)character )->fn_0054a8c8() >= (unsigned int)( (tCampaignInfo&)*(tAccessPointer< int, int >&)campaign ).m_c0
        && !( (fn_005430ad_owner*)character )->fn_005430ad() )
    {
        index = fn_00580146( ( (tCampaignInfo&)*(tAccessPointer< int, int >&)campaign ).m_c4 );
        if( index != -1 )
            ( (fn_0053f25c_owner*)field_04 )->fn_0053f2b7( 1 );
    }
    ( (tAccessPointer_0060422e&)campaign ).Done();
    return index;
}

// HYPOTHESIS: the starbase construction mission, for a character whose fleet can build one (0x00543294)
// in a hex its own empire holds; -2 in any other hex. The hex's values at 0 and 1 are read as
// integers, as TaskPrepareMatchedMission.cpp does; the casts name the classes the functions are
// claimed on.
// FUNCTION: STARFLEETOP 0x00580077
int tTaskDetermineMissionList::fn_00580077()
{
    int index = -1;
    if( ( (const fn_005430ad_owner*)&( (tMetaMapNormalHex*)field_0c )->fn_005e488e() )->fn_00543294() )
    {
        int empire = *(const int32*)&( (tMetaMapHex*)( (fn_0057e160_owner*)field_0c )->fn_0057e160() )->fn_0053a2fc().find( 0 )->second;
        int cartel = *(const int32*)&( (tMetaMapHex*)( (fn_0057e160_owner*)field_0c )->fn_0057e160() )->fn_0053a2fc().find( 1 )->second;
        int race = ( (fn_005430ad_owner*)&( (tMetaMapNormalHex*)field_0c )->fn_005e488e() )->fn_005434a3();
        if( empire != race && cartel != race )
            index = -2;
        else
            index = fn_00580146( g_00c38790_Owner::g_00c38790 );
    }
    return index;
}

// FUNCTION: STARFLEETOP 0x00580146
int tTaskDetermineMissionList::fn_00580146( std::string name )
{
    int index = 0;
    for( std::vector<tMissionProfile::tMissionInfo>::iterator it = field_10.begin(); it != field_10.end(); ++it, ++index )
    {
        if( name.compare( it->field_0c->field_14 ) == 0 )
            return index;
    }
    return -1;
}

#include "unsorted/fn_0053f491_elem.h"

// Defined in unsorted/tTaskDetermineMissionList_005816BC.cpp (0x005819ba).
template<> std::vector< fn_0053f491_elem >::iterator std::vector< fn_0053f491_elem >::erase( iterator _P );

// HYPOTHESIS: adds an empty profile to the character's prepared missions. field_04 is the
// tPreparedMissions the accessors at 0x0053f25c belong to, whose elements are tMissionProfiles.
// FUNCTION: STARFLEETOP 0x005801a4
void tTaskDetermineMissionList::fn_005801a4()
{
    tMissionProfile profile;
    profile.field_6c = 0;
    profile.field_70 = ( (fn_0057e159_owner*)field_0c )->fn_0057e159();
    profile.field_40 = tDateAndTime::GetCurrentTime();
    profile.field_64 = ( (fn_0053f25c_owner*)field_04 )->fn_0053f273();
    profile.field_68 = ( (fn_0053f25c_owner*)field_04 )->fn_0053f27a();
    profile.field_54.push_back( ( (tPreparedMissions*)field_04 )->GetCharacterID() );
    ( (std::vector< tMissionProfile >*)( (fn_0053f25c_owner*)field_04 )->fn_0053f25c() )->push_back( profile );
}

// HYPOTHESIS: field_04 is the class of the accessors at 0x0053f25c.
// FUNCTION: STARFLEETOP 0x00580266
void tTaskDetermineMissionList::fn_00580266( int index )
{
    int position = 0;
    for( std::vector< fn_0053f491_elem >::iterator it = ( (fn_0053f25c_owner*)field_04 )->fn_0053f25c()->begin();
         it != ( (fn_0053f25c_owner*)field_04 )->fn_0053f25c()->end(); ++it, ++position )
    {
        if( position == index )
        {
            ( (fn_0053f25c_owner*)field_04 )->fn_0053f25c()->erase( it );
            break;
        }
    }
}

// HYPOTHESIS: fills a profile in with one of the missions: the preferred one, or the one of the
// highest weighted score, or, when the settings ask for it, a random one whose score beats a random
// threshold. A negative score rules a mission out; one another profile already offers gets -3.
// MATCH-ONLY: the score lists are declared as fn_005717f7_vector for the name of their destructor;
// the other casts name the classes the settings' accessors and the folded functions are claimed on.
// HYPOTHESIS: not exact by one instruction: where the other profile's mission is loaded (0x005804e7)
// the original has eax as the base and ecx as the index, and here the two are the other way round.
// Tried for that load: begin() + j (turns the load at 0x005803f1 round too); with field_10[i] there,
// begin() + j, j + begin() and [j] on a vector of tMissionProfile (all the same as now), and a
// reference to the other profile (adds first, one byte longer). Also begin()[j], and begin() + index
// for the profile at the top with [j] or begin() + j here (each turns only the load at 0x005803f1
// round); a local reference to the vector (the same as now); a reference to the other profile's
// field_0c (adds first, three bytes longer). Also continue for j == index, j declared before
// numProfiles, and an inline getter for both missions' field_0c (all the same as now); a local pointer
// to the first profile, and no local for the roll (each turns only the load at 0x005803f1 round).
// Also other declared and then assigned, [j] on a const vector, an inline function that returns the
// profile, and otherName == name for the compare (all the same as now).
// FUNCTION: STARFLEETOP 0x005802a7
bool tTaskDetermineMissionList::fn_005802a7( int index, int preferred )
{
    const char* const sourcePath = "F:\\Projects\\Taldren\\Projects\\SFC2_5\\Meta\\Servers\\Mission\\AsynchMissionProcedures\\TaskDetermineMissionList.cpp";
    tMissionProfile& profile = (tMissionProfile&)( *( (fn_0053f25c_owner*)field_04 )->fn_0053f25c() )[index];
    int count = field_10.size();
    if( count == 0 )
    {
        fn_00404e8a( nLog::error, *(const std::string*)( (fn_0057e167_owner*)field_0c )->fn_0057e167() ) << "FillOutMissionProfile() has no missions to select from!" << nLog::report;
        return false;
    }

    fn_005717f7_vector missionScores;
    ( (std::vector<fn_0058195b_elem*>&)missionScores ).assign( count, 0 );
    if( !fn_00580deb( (int)&profile, (std::vector<int>&)missionScores ) )
        return false;

    fn_005717f7_vector teamScores;
    ( (std::vector<fn_0058195b_elem*>&)teamScores ).assign( count, 0 );
    fn_00580a5d( (int)&profile, (std::vector<int>&)teamScores );

    fn_005717f7_vector scores;
    ( (std::vector<fn_0058195b_elem*>&)scores ).assign( count, 0 );

    int highest = -1;
    int highestIndex = 0;
    float missionWeight = ( (fn_00585ee6_owner*)( (fn_00598e8d_owner*)field_08 )->fn_00598e8d() )->fn_00585ee6();
    float teamWeight = ( (fn_00585f05_owner*)( (fn_00598e8d_owner*)field_08 )->fn_00598e8d() )->fn_00585f05();
    for( int i = 0; i < count; ++i )
    {
        const fn_0053d60f_arg* mission = ( field_10.begin() + i )->field_0c;
        int missionScore = ( (std::vector<int>&)missionScores )[i];
        int teamScore = ( (std::vector<int>&)teamScores )[i];
        ( (std::vector<int>&)scores )[i] = missionScore >= 0 && teamScore >= 0 ? (int)( missionScore * missionWeight + teamScore * teamWeight ) : -1;

        if( ( (std::vector<int>&)scores )[i] > 0 )
        {
            // HYPOTHESIS: a word in the part of the mission's record not laid out yet.
            if( *(const int*)mission->field_44 == 1 )
                ( (std::vector<int>&)scores )[i] = -5;
            int chance = mission->field_7c;
            if( chance > 1 )
            {
                int roll = rand() % chance;
                if( roll != 0 )
                    ( (std::vector<int>&)scores )[i] = -2;
            }

            std::string name;
            name = mission->field_14;
            int numProfiles = ( (fn_0053f25c_owner*)field_04 )->fn_0053f25c()->size();
            for( int j = 0; j < numProfiles; ++j )
            {
                if( j != index )
                {
                    const fn_0053d60f_arg* other = ( (tMissionProfile&)( *( (fn_0053f25c_owner*)field_04 )->fn_0053f25c() )[j] ).field_0c.field_0c;
                    if( other )
                    {
                        std::string otherName;
                        otherName = other->field_14;
                        if( otherName.compare( name ) == 0 )
                            ( (std::vector<int>&)scores )[i] = -3;
                    }
                    else
                        ( (std::vector<int>&)scores )[i] = -4;
                }
            }
        }
        if( ( (std::vector<int>&)scores )[i] > highest )
        {
            highest = ( (std::vector<int>&)scores )[i];
            highestIndex = i;
        }
    }

    if( preferred > -1 )
    {
        if( !( preferred <= field_10.size() ) )
        {
            nException::tValidationFailed failed( "missionSpecIdx <= fWorkingMissionInfoVector.size()", sourcePath, 503 );
            failed.ReportException();
        }
        profile.field_0c = field_10[preferred];
        return true;
    }
    if( ( (fn_00585f24_owner*)( (fn_00598e8d_owner*)field_08 )->fn_00598e8d() )->fn_00585f24() == 0 )
    {
        if( ( (std::vector<int>&)scores )[highestIndex] < 0 )
        {
            fn_00404e8a( nLog::info, *(const std::string*)( (fn_0057e167_owner*)field_0c )->fn_0057e167() ) << "No missions were scored high enough to match this character" << nLog::report;
            return false;
        }
        profile.field_0c = field_10[highestIndex];
        return true;
    }

    int tries = ( (fn_00585f3f_owner*)( (fn_00598e8d_owner*)field_08 )->fn_00598e8d() )->fn_00585f3f();
    int selected = 0;
    bool found = false;
    if( highest < 0 )
        tries = 0;
    for( ; tries > 0 && !found; --tries )
    {
        int threshold = rand() % highest;
        selected = rand() % count;
        if( ( (std::vector<int>&)scores )[selected] > threshold )
            found = true;
    }
    if( tries > 0 )
    {
        profile.field_0c = field_10[selected];
        return true;
    }
    if( ( (std::vector<int>&)scores )[highestIndex] < 0 )
    {
        fn_00404e8a( nLog::info, *(const std::string*)( (fn_0057e167_owner*)field_0c )->fn_0057e167() ) << "No missions where scored high enough to match this character!" << nLog::report;
        return false;
    }
    profile.field_0c = field_10[highestIndex];
    return true;
}

// HYPOTHESIS: how well a character suits a team:the high half of field_14 is the relation the
// team asks for, field_18 the races it takes, and the character's race's tension with the
// matched character's own is weighed against the settings' two limits. The casts name the classes
// the functions are claimed on.
// FUNCTION: STARFLEETOP 0x00580722
int tTaskDetermineMissionList::fn_00580722( tServCharacter* character, const tTeamInfo* team )
{
    const char* const sourcePath = "F:\\Projects\\Taldren\\Projects\\SFC2_5\\Meta\\Servers\\Mission\\AsynchMissionProcedures\\TaskDetermineMissionList.cpp";
    if( team->field_60.field_0x10 == 2 || team->field_60.field_0x10 == 0 )
        return 0;

    int ownRace = ( (fn_005430ad_owner*)&( (tMetaMapNormalHex*)field_0c )->fn_005e488e() )->fn_005434a3();
    int race = ( (fn_005430ad_owner*)character )->fn_005434a3();
    int32u relation = team->field_14 & 0xffff0000;
    if( !( team->field_18 & ( 1 << race ) ) && race != 23 )
        return 0;

    std::vector< tPoliticalTensionMatrix::tPoliticalTensionVector >::iterator tensions;
    ( (nAsyncMissionProcedures::tMatchCharacter*)field_0c )->fn_0057e070( tensions );
    float tension = ( (fn_00586017_owner*)( (fn_00598e8d_owner*)field_08 )->fn_00598e8d() )->fn_005860c0();
    float lowest = 1.0f;
    if( race < 16 )
    {
        std::vector< tPoliticalTensionMatrix::tPoliticalTensionVector::tPoliticalTension >::iterator i = tensions->field_0x10.begin();
        bool found = false;
        for( ; i != tensions->field_0x10.end(); ++i )
        {
            if( i->field_0x14 < lowest )
                lowest = i->field_0x14;
            if( i->field_0xc == race )
            {
                tension = i->field_0x14;
                found = true;
            }
        }
        if( !found )
        {
            nException::tValidationFailed failed( "found", sourcePath, 614 );
            failed.ReportException();
        }
    }

    float low = ( (fn_00586017_owner*)( (fn_00598e8d_owner*)field_08 )->fn_00598e8d() )->fn_0058609e();
    float high = ( (fn_00586017_owner*)( (fn_00598e8d_owner*)field_08 )->fn_00598e8d() )->fn_005860c0();
    bool excluded = race == 16 || race == 17;
    int score = ( (fn_00585f5a_owner*)( (fn_00598e8d_owner*)field_08 )->fn_00598e8d() )->fn_00585f5a();
    switch( relation )
    {
    case 0x10000:
        if( race != ownRace )
            score = 0;
        if( excluded )
            score = 0;
        break;
    case 0x20000:
        if( tension < high )
            score = ( (fn_00585f75_owner*)( (fn_00598e8d_owner*)field_08 )->fn_00598e8d() )->fn_00585f75();
        if( tension < low )
            score = 0;
        break;
    case 0x30000:
        if( tension < high )
            score = ( (fn_00585f75_owner*)( (fn_00598e8d_owner*)field_08 )->fn_00598e8d() )->fn_00585f75();
        if( tension != 1.0 )
            score = ( (fn_00585fab_owner*)( (fn_00598e8d_owner*)field_08 )->fn_00598e8d() )->fn_00585fab();
        if( tension < low )
            score = 0;
        break;
    case 0x40000:
        if( tension > low )
            score = ( (fn_00585f90_owner*)( (fn_00598e8d_owner*)field_08 )->fn_00598e8d() )->fn_00585f90();
        if( tension > high )
            score = 0;
        if( excluded )
            score = 0;
        break;
    case 0x50000:
        if( tension < low && tension != lowest )
            score = ( (fn_00585fc6_owner*)( (fn_00598e8d_owner*)field_08 )->fn_00598e8d() )->fn_00585fc6();
        if( tension < high )
            score = 0;
        if( excluded )
            score = 0;
        break;
    case 0x60000:
        if( excluded )
            score = 0;
        break;
    case 0x70000:
        if( race == ownRace )
            score = 0;
        if( excluded )
            score = 0;
        break;
    default:
        {
            nException::tValidationFailed failed( "false", sourcePath, 760 );
            failed.ReportException();
        }
        break;
    }
    return score;
}
