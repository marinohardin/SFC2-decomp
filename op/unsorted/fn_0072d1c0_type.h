//	fn_0072d1c0_type.h: the vector whose deleting destructor is 0x0072d1c0.
// Evidence:  its own code and its call in 0x00727d20

#pragma once

#include <vector>

#include "Common/SmartPtr.h"
#include "unsorted/tLanguageTag.h"

// HYPOTHESIS: the deleting destructor of a vector of smart pointers, destroyed by 0x00729470.
struct fn_0072d1c0_type : public std::vector< tSmartPtr<tLanguageTag> >
{
	fn_0072d1c0_type *fn_0072d1c0( unsigned char flags );
};
