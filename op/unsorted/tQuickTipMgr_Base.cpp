// Unit:      unsorted/tQuickTipMgr_Base.cpp
// Functions: 0x004c7a47 to 0x004c7a4e, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tQuickTipMgr_SFC.h"

// 0x004c7a47, the destructor, is inline in the header.
// MATCH-ONLY: never called; makes VC6 emit it out of line.
#pragma inline_depth( 0 )
void fn_004c7a47_use( tQuickTipMgr_Base *manager )
{
	manager->tQuickTipMgr_Base::~tQuickTipMgr_Base();
}
#pragma inline_depth()
