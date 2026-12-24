//	fn_00571ade_pair.h: the tree value 0x00571ade destroys.
// Evidence:  its own functions (original class unknown)

#ifndef fn_00571ade_pair_h
#define fn_00571ade_pair_h 1

#include "unsorted/fn_005717f7_vector.h"

// HYPOTHESIS: the destructor of the map's value_type (long key, vector at +4), which destroys the vector.
struct fn_00571ade_pair {
	long first;
	fn_005717f7_vector second;
	~fn_00571ade_pair();
	void* fn_00707380(unsigned char flags);
};

#endif // fn_00571ade_pair_h
