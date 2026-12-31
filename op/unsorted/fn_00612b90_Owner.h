//	fn_00612b90_Owner.h: the vector of 0xc-byte elements whose capacity 0x00612b90 returns.

#ifndef fn_00612b90_Owner_h
#define fn_00612b90_Owner_h 1

#include <vector>

#include "unsorted/fn_00612be0_vector.h"

// HYPOTHESIS: the owner of a vector of 0xc-byte elements at its start; only its capacity is read.
class fn_00612b90_Owner
{
public:
	int fn_00612b90();

	std::vector<fn_00612be0_vector::entry> field_0;
};

#endif // fn_00612b90_Owner_h
