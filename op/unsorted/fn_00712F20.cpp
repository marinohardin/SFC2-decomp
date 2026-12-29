// Unit:      unsorted/fn_00712F20.cpp
// Functions: 0x00712f20 to 0x00712f90, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <map>
#include <string>
#include "unsorted/tStats.h"
#include "unsorted/fn_00712f90_tree.h"

// MATCH-ONLY: never called; it makes VC6 emit the erase (0x00712f90) out of line.
#pragma inline_depth(0)
void fn_00712f90_use( fn_00712f90_tree* tree, const fn_00712f90_tree::iterator& at )
{
	tree->erase( at );
}
#pragma inline_depth()
