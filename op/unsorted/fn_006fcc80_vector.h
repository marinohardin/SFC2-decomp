//	fn_006fcc80_vector.h: the two members of the allocator list's vector that the game kept one copy of,
//	vector::_Xran (0x006fcc80) and vector::insert (0x006fcd60).
//
//	MATCH-ONLY: they are specializations defined in unsorted/fn_006FC000.cpp; a unit that uses the list
//	must see this before its first use, with DYNAMIC_ALLOCATOR_PUBLIC_INFO set.
#if !defined( fn_006fcc80_vector_h )
#define fn_006fcc80_vector_h

#include "Common/DynamicAllocator.h"

template<> void std::vector< tDynamicAllocator::tAllocatorInfo >::_Xran() const;
template<> void std::vector< tDynamicAllocator::tAllocatorInfo >::insert( iterator _P, size_type _M, const tDynamicAllocator::tAllocatorInfo& _X );

#endif
