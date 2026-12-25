// Unit:      unsorted/tSndMgr_Base.cpp
// Functions: 0x00484073 to 0x00484073, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tSndMgr_Base.h"

// MATCH-ONLY: never called; constructing the class makes VC6 emit its vftable and with it the
// deleting destructor (claimed in the header).
tSndMgr_Base *fn_00484073_use()
{
	return new tSndMgr_Base;
}
