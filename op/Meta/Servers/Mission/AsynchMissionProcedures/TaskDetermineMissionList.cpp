#include <stdlib.h>
#include <vector>

#include "Common/Exceptions/Validate.h"
#include "Common/Object.h"
#include "unsorted/tMissionProfile.h"

// The class is in unsorted/tMissionMatcherCtlrS.h; empty lines keep the line numbers.
#include "unsorted/tMissionMatcherCtlrS.h"






#include "Meta/Servers/Mission/AsynchMissionProcedures/TaskDetermineMissionList.h"
// The class is in Meta/Servers/Mission/AsynchMissionProcedures/TaskDetermineMissionList.h; empty lines keep the line numbers.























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
