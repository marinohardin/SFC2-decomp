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
    // HYPOTHESIS: 0x005816bc is a member by its address alone; it does not use this. 0x00581813 is
    // one by the members it reads: the controller at +0x08 and the vector of missions at +0x10.
    int fn_005816bc( int32 terrain, int32 flags );
    void fn_00581813( const tServCharacter& character, std::vector<int>& scores );

    void* field_04;
    tMissionMatcherCtlrS* field_08;
    void* field_0c;
    std::vector<tMissionProfile::tMissionInfo> field_10;
};

// HYPOTHESIS: 0x20, the end of the last member the constructor writes.
typedef char tTaskDetermineMissionList_size_is_0x20[ sizeof( tTaskDetermineMissionList ) == 0x20 ? 1 : -1 ];

#endif
