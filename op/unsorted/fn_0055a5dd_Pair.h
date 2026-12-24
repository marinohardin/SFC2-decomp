//	fn_0055a5dd_Pair.h: the pair 0x0055a5dd builds and 0x00559129 copies.
// Evidence:  its own functions (original class unknown)

#ifndef fn_0055a5dd_Pair_h
#define fn_0055a5dd_Pair_h 1

#include "Common/Database/DatabaseID.h"
#include "unsorted/tStoresState__tFighterInfo.h"
#include "unsorted/tStoresState.h"

// HYPOTHESIS: the value of the tree of 0x0055a62f, a (tID, tStoresState::tItemRates) pair as
// fn_00558621_Pair: its 0x68 bytes fill the node from +0x10 to the colour at +0x78. The symbol
// table names its constructors nDatabase::tID::tID.
struct fn_0055a5dd_Pair
{
	// 0x00559129, the copy constructor.
	fn_0055a5dd_Pair(const fn_0055a5dd_Pair& other);
	fn_0055a5dd_Pair(const nDatabase::tID& a, const tStoresState::tItemRates& b);
	nDatabase::tID first;
	tStoresState::tItemRates second;
};

#endif // fn_0055a5dd_Pair_h
