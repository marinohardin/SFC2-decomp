//	fn_005572ff_Pair.h: the value of a tree's node whose destructor is 0x005572ff.

#ifndef fn_005572ff_Pair_h
#define fn_005572ff_Pair_h 1

#include "Common/Database/DatabaseID.h"
#include "unsorted/tAuctionItem.h"

// HYPOTHESIS: the owning class is unknown; a (tID, tAuctionItem) pair, as fn_00558621_Pair.
struct fn_005572ff_Pair
{
	nDatabase::tID first;
	tAuctionItem second;
	// 0x005573cb; the symbol table names it nDatabase::tID::tID.
	fn_005572ff_Pair(const nDatabase::tID& a, const tAuctionItem& b);
	// 0x005571ad, the copy constructor; the symbol table names it nDatabase::tID::tID.
	fn_005572ff_Pair(const fn_005572ff_Pair& other);
};

#endif	// fn_005572ff_Pair_h
