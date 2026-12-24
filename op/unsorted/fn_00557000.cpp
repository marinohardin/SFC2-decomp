// Unit:      unsorted/fn_00557000.cpp
// Functions: 0x00557011 to 0x0055763a, 13 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Database/DatabaseID.h"
#include "unsorted/tAuctionItem.h"
#include <new>

// HYPOTHESIS: the library allocator's construct() instantiation for nDatabase::tID.
// HYPOTHESIS: the original calls 0x005571ad, a constructor the table names tID but which is not
// the one at 0x006fa410 that this calls; which constructor it is has not been recovered.
// FUNCTION: STARFLEETOP 0x00557180
void fn_00557180(nDatabase::tID* _P, int32u _V)
{
	new ((void*)_P) nDatabase::tID(_V);
}

// HYPOTHESIS: the owning class is unknown; a (tID, tAuctionItem) pair, as fn_00558621_Pair.
struct fn_005572ff_Pair
{
	nDatabase::tID first;
	tAuctionItem second;
};

// MATCH-ONLY: never called; with inlining off it makes VC6 emit the implicit destructor.
#pragma inline_depth(0)
void fn_005572ff_use( fn_005572ff_Pair* pair )
{
	pair->fn_005572ff_Pair::~fn_005572ff_Pair();
}
#pragma inline_depth()

// The destructor is implicit.
// FUNCTION: STARFLEETOP 0x005572ff ??1fn_005572ff_Pair@@QAE@XZ
