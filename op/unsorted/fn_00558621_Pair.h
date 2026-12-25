//	fn_00558621_Pair.h: the pair 0x005585ce copies and 0x00558621 destroys.
// Evidence:  its own functions (original class unknown)

#ifndef fn_00558621_Pair_h
#define fn_00558621_Pair_h 1

#include "Common/Database/DatabaseID.h"
#include "unsorted/tShip.h"

// HYPOTHESIS: the node's value is a (tID, tShip) pair, read through fn_00558621_Pair
struct fn_00558621_Pair
{
	nDatabase::tID first;
	tShip second;
	// MATCH-ONLY: the implicit copy constructor, declared so that it carries its address (0x005585ce).
	fn_00558621_Pair(const fn_00558621_Pair& other);
	// 0x005586ed; the symbol table names it nDatabase::tID::tID.
	fn_00558621_Pair(const nDatabase::tID& a, const tShip& b);
	// The destructor (0x00558621) is implicit.
};

#endif // fn_00558621_Pair_h
