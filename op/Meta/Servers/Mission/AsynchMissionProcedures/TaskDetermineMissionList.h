//	TaskDetermineMissionList.h
//
//	tTaskDetermineMissionList, the task that chooses the missions on offer.
//
#if !defined( TaskDetermineMissionList_h )
#define TaskDetermineMissionList_h

#include <string>
#include <vector>
#include "unsorted/tMissionProfile.h"
#include "unsorted/tMissionMatcherCtlrS.h"

// RTTI names the task. Its constructor at 0x0057fac3 gives the field offsets,
// and its destructor at 0x0057fb11 passes the vector at +0x10 for cleanup.
class tTaskDetermineMissionList
{
public:
    // HYPOTHESIS: the meaning of the first and third arguments.
    tTaskDetermineMissionList( void* param_1, tMissionMatcherCtlrS* param_2, void* param_3 );
    virtual ~tTaskDetermineMissionList();
    bool fn_0057fb1f();

private:
    int fn_0057fc4a();
    void fn_0057fd15();
    int fn_0057fea8();
    int fn_0057ff9c();
    int fn_00580077();
    void fn_005801a4();
    void fn_00580266(int index);
    bool fn_005802a7(int index, int preferred);
    int fn_00580146( std::string name );
    // HYPOTHESIS: a character's score for a team's place; 0 when it cannot take it.
    int fn_00580722( tServCharacter* character, const tTeamInfo* team );
    // HYPOTHESIS: the highest score on each mission's teams, -1 once a team holds a negative one.
    void fn_005809c7( std::vector<int>& scores );
    // HYPOTHESIS: the first parameter's type; the function does not read it.
    void fn_00580a5d( int param_1, std::vector<int>& scores );
    // HYPOTHESIS: a character's score for a team by the ships it has; the two flags are the
    // mission's bits 0x20 and 0x40.
    int fn_00580bd2( tServCharacter* character, std::vector<tTeamInfo>::iterator& team, bool param_3, bool param_4 );
    // HYPOTHESIS: each mission's score for the matched character, false when there is no mission;
    // the function does not read the first parameter, whose type is not known.
    bool fn_00580deb( int param_1, std::vector<int>& scores );
    // HYPOTHESIS: 0x005816bc is a member by its address alone; it does not use this. 0x00581813 is
    // one by the members it reads: the controller at +0x08 and the vector of missions at +0x10.
    int fn_005816bc( int32 terrain, int32 flags );
    // The next two do not use this either; their caller, 0x00580deb, loads it into ecx.
    int fn_0058173f( int32 flags, int32 mask );
    int fn_005817a8( int8u flags, int32 mask );
    void fn_00581813( const tServCharacter& character, std::vector<int>& scores );

    void* field_04;
    tMissionMatcherCtlrS* field_08;
    void* field_0c;
    std::vector<tMissionProfile::tMissionInfo> field_10;
};

// HYPOTHESIS: 0x20, the end of the last member the constructor writes.
typedef char tTaskDetermineMissionList_size_is_0x20[ sizeof( tTaskDetermineMissionList ) == 0x20 ? 1 : -1 ];

#endif
