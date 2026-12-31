// Unit:      unsorted/fn_006FD000.cpp
// Functions: 0x006fd030 to 0x006fd1c0, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <algorithm>

// MATCH-ONLY: the allocator list's element type is private to tDynamicAllocator, and this unit's
// function takes it.
#define DYNAMIC_ALLOCATOR_PUBLIC_INFO
#include "Common/DynamicAllocator.h"

// The library's partition step of std::sort (<algorithm>), for the allocator list, written as a
// specialization so its body sits in this unit.
namespace std
{
// FUNCTION: STARFLEETOP 0x006fd1c0
template<> tDynamicAllocator::tAllocatorInfo* _Unguarded_partition( tDynamicAllocator::tAllocatorInfo* _F, tDynamicAllocator::tAllocatorInfo* _L, tDynamicAllocator::tAllocatorInfo _Piv )
	{for (; ; ++_F)
		{for (; *_F < _Piv; ++_F)
			;
		for (; _Piv < *--_L; )
			;
		if (_L <= _F)
			return (_F);
		iter_swap(_F, _L); }}
}
