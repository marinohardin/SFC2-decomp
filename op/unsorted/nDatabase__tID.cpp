// Unit:      unsorted/nDatabase__tID.cpp
// Functions: 0x0055beb5 to 0x0055c152, 10 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Database/DatabaseID.h"
#include "unsorted/tStoresState.h"

// HYPOTHESIS: the owning class is unknown; a (tID, tStoresState) pair, as fn_00558621_Pair.
struct fn_0055bf8c_Pair
{
	nDatabase::tID first;
	tStoresState second;
};

// MATCH-ONLY: never called; with inlining off it makes VC6 emit the implicit destructor.
#pragma inline_depth(0)
void fn_0055bf8c_use( fn_0055bf8c_Pair* pair )
{
	pair->fn_0055bf8c_Pair::~fn_0055bf8c_Pair();
}
#pragma inline_depth()

// The destructor is implicit.
// FUNCTION: STARFLEETOP 0x0055bf8c ??1fn_0055bf8c_Pair@@QAE@XZ
