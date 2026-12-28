//	fn_0072d170_type.h: the vector whose deleting destructor is 0x0072d170.
// Evidence:  its own code and its call in 0x00727d20

#pragma once

#include <vector>

#include "unsorted/fn_0072c2d0_elem.h"

// HYPOTHESIS: the deleting destructor of a vector whose elements 0x00722c10 destroys.
struct fn_0072d170_type : public std::vector< fn_0072c2d0_elem >
{
	fn_0072d170_type *fn_0072d170( unsigned char flags );
};
