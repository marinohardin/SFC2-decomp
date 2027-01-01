//	fn_006fd030_sort.h: the library's _Sort and _Unguarded_partition (<algorithm>) for the allocator list.
//
//	MATCH-ONLY: specializations, in this order so that VC6 has seen the partition's body and expands it
//	in _Sort, as the original does. Inline, so that every unit that emits them compiles the claimed
//	copies; fn_emit_006fd030 in unsorted/fn_006FD000.cpp makes that unit emit both.
#if !defined( fn_006fd030_sort_h )
#define fn_006fd030_sort_h

#include <algorithm>

// MATCH-ONLY: the allocator list's element type is private to tDynamicAllocator, and the
// functions take it.
#define DYNAMIC_ALLOCATOR_PUBLIC_INFO
// MATCH-ONLY: the header's plain declaration of _Unguarded_partition is turned aside to an unused
// template: after it VC6 does not expand the inline one below in _Sort (0x006fd030).
namespace std { template<class _RI, class _Ty> _RI fn_emit_006fd1c0( _RI _F, _RI _L, _Ty _Piv ); }
#define _Unguarded_partition fn_emit_006fd1c0
#include "Common/DynamicAllocator.h"
#undef _Unguarded_partition

// The library's partition step of std::sort (<algorithm>), for the allocator list, written as a
// specialization so that the claim has a line of its own.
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

namespace std
{
// FUNCTION: STARFLEETOP 0x006fd030
template<> inline void _Sort( tDynamicAllocator::tAllocatorInfo* _F, tDynamicAllocator::tAllocatorInfo* _L, tDynamicAllocator::tAllocatorInfo* )
	{for (; _SORT_MAX < _L - _F; )
		{tDynamicAllocator::tAllocatorInfo* _M = _Unguarded_partition(_F, _L, _Median(tDynamicAllocator::tAllocatorInfo(*_F),
			tDynamicAllocator::tAllocatorInfo(*(_F + (_L - _F) / 2)), tDynamicAllocator::tAllocatorInfo(*(_L - 1))));
		if (_L - _M <= _M - _F)
			_Sort(_M, _L, (tDynamicAllocator::tAllocatorInfo*)0), _L = _M;
		else
			_Sort(_F, _M, (tDynamicAllocator::tAllocatorInfo*)0), _F = _M; }}
}

#endif
