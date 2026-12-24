#include <stdlib.h>
#include <vector>

#include "Common/Exceptions/Validate.h"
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
#include "unsorted/fn_00582ccb_owner.h"
#include "unsorted/fn_00585e26_owner.h"
#include "unsorted/fn_00585e3e_owner.h"
#include "unsorted/fn_00585e56_owner.h"
#include "unsorted/fn_00585e6e_owner.h"
#include "unsorted/fn_00585e86_owner.h"
#include "unsorted/fn_00585e9e_owner.h"
#include "unsorted/fn_00585eb6_owner.h"
#include "unsorted/fn_00585ece_owner.h"
#include "unsorted/fn_00586017_owner.h"
#include "unsorted/fn_00598e8d_owner.h"
#include "unsorted/tAccessPointer_0060422e.h"
#include "unsorted/tClientCharacter.h"
#include "unsorted/tMetaMapControl.h"

// The folded operator* (0x00604259), claimed in tMetaClientPlayerListPanel__tRemoveItem.cpp.
template<> int& tAccessPointer< int, int >::operator*();

// MATCH-ONLY: the cast names the folded Done (0x005f4352) by its one symbol, as
// unsorted/fn_0042C000.cpp does.
template<> inline tAccessPointer<std::vector<int>, tSingleAccessWrapper<std::vector<int> > >::~tAccessPointer()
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
    tSingleAccessWrapper< std::vector< int > >::iPtr campaign = ( (fn_00582ccb_owner*)field_08 )->fn_00582d40();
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

// Defined in unsorted/fn_00581000.cpp (0x005819ba).
template<> std::vector< fn_0053f491_elem >::iterator std::vector< fn_0053f491_elem >::erase( iterator _P );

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
