//	fn_0055bf8c_Pair.h: the pair 0x0055bf8c destroys.
// Evidence:  its own functions (original class unknown)

#ifndef fn_0055bf8c_Pair_h
#define fn_0055bf8c_Pair_h 1

#include "Common/Database/DatabaseID.h"
#include "unsorted/tStoresState.h"

// HYPOTHESIS: the owning class is unknown; a (tID, tStoresState) pair, as fn_00558621_Pair.
struct fn_0055bf8c_Pair
{
	nDatabase::tID first;
	tStoresState second;
	// 0x0055bf23, the copy constructor.
	fn_0055bf8c_Pair( const fn_0055bf8c_Pair& source );
	~fn_0055bf8c_Pair();
};

#endif // fn_0055bf8c_Pair_h
