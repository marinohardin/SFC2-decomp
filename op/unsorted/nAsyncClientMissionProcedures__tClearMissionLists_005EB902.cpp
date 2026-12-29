// Unit:      unsorted/nAsyncClientMissionProcedures__tClearMissionLists_005EB902.cpp
// Functions: 0x005eb902 to 0x005eb902, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Log/LogStream.h"
#include "unsorted/tPanelMgr.h"
#include "unsorted/tMetaClientMissionPanelCreator.h"
#include "unsorted/nAsyncClientMissionProcedures__tClearMissionLists.h"

class fn_0060a54d_class;
fn_0060a54d_class *fn_00607d61();

// FUNCTION: STARFLEETOP 0x005eb902
void nAsyncClientMissionProcedures::tClearMissionLists::fn_005eb902( const nDataStore::tBuffer* buffer )
{
	nLog::info << "MetaClient: kClearMissionLists" << nLog::report;

	reinterpret_cast<tMetaClientMissionPanel*>( reinterpret_cast<tPanelMgr*>( fn_00607d61() )->fn_0060a500() )->fn_005ed6d1();
}
