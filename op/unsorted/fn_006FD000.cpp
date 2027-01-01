// Unit:      unsorted/fn_006FD000.cpp
// Functions: 0x006fd030 to 0x006fd1c0, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

// 0x006fd030 and 0x006fd1c0, the library's _Sort and _Unguarded_partition for the allocator list, are in
// this header.
#include "unsorted/fn_006fd030_sort.h"

// MATCH-ONLY: never called; it makes this unit emit std::_Sort (0x006fd030) and
// std::_Unguarded_partition (0x006fd1c0).
void fn_emit_006fd030( void (**sort)( tDynamicAllocator::tAllocatorInfo*, tDynamicAllocator::tAllocatorInfo*, tDynamicAllocator::tAllocatorInfo* ),
	tDynamicAllocator::tAllocatorInfo* (**partition)( tDynamicAllocator::tAllocatorInfo*, tDynamicAllocator::tAllocatorInfo*, tDynamicAllocator::tAllocatorInfo ) )
{
	*partition = std::_Unguarded_partition;
	*sort = std::_Sort;
}
