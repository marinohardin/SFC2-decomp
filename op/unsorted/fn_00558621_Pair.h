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
	// MATCH-ONLY: the original's destructor is implicit; only the unit that holds its out-of-line copy
	// (0x00558621) declares it.
#ifdef FN_00558621_PAIR_OUT_OF_LINE_DESTRUCTOR
	~fn_00558621_Pair();
#endif
};

#endif // fn_00558621_Pair_h
