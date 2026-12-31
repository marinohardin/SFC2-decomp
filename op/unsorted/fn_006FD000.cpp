// Unit:      unsorted/fn_006FD000.cpp
// Functions: 0x006fd030 to 0x006fd1c0, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <algorithm>

// MATCH-ONLY: the allocator list's element type is private to tDynamicAllocator, and this unit's
// function takes it.
#define DYNAMIC_ALLOCATOR_PUBLIC_INFO
// MATCH-ONLY: the header's plain declaration of _Unguarded_partition is turned aside to an unused
// template: after it VC6 does not expand the inline one below in _Sort (0x006fd030).
namespace std { template<class _RI, class _Ty> _RI fn_emit_006fd1c0( _RI _F, _RI _L, _Ty _Piv ); }
#define _Unguarded_partition fn_emit_006fd1c0
#include "Common/DynamicAllocator.h"
#undef _Unguarded_partition

// The library's partition step of std::sort (<algorithm>), for the allocator list, written as a
// specialization so its body sits in this unit.
namespace std
{
// FUNCTION: STARFLEETOP 0x006fd1c0
template<> inline tDynamicAllocator::tAllocatorInfo* _Unguarded_partition( tDynamicAllocator::tAllocatorInfo* _F, tDynamicAllocator::tAllocatorInfo* _L, tDynamicAllocator::tAllocatorInfo _Piv )
	{for (; ; ++_F)
		{for (; *_F < _Piv; ++_F)
			;
		for (; _Piv < *--_L; )
			;
		if (_L <= _F)
			return (_F);
		iter_swap(_F, _L); }}
}

// 0x006fd030, the library's _Sort for the same list, is in unsorted/fn_006fd030_sort.h.
#include "unsorted/fn_006fd030_sort.h"

// MATCH-ONLY: never called; it makes this unit emit std::_Sort (0x006fd030) and
// std::_Unguarded_partition (0x006fd1c0).
void fn_emit_006fd030( void (**sort)( tDynamicAllocator::tAllocatorInfo*, tDynamicAllocator::tAllocatorInfo*, tDynamicAllocator::tAllocatorInfo* ),
	tDynamicAllocator::tAllocatorInfo* (**partition)( tDynamicAllocator::tAllocatorInfo*, tDynamicAllocator::tAllocatorInfo*, tDynamicAllocator::tAllocatorInfo ) )
{
	*partition = std::_Unguarded_partition;
	*sort = std::_Sort;
}
