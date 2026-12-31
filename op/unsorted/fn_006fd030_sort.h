//	fn_006fd030_sort.h: the library's _Sort (<algorithm>) for the allocator list.
//
//	MATCH-ONLY: a specialization for unsorted/fn_006FD000.cpp alone, which includes it after its
//	inline _Unguarded_partition (0x006fd1c0), so that VC6 has seen that body and expands it here, as the
//	original does. Inline, so that the copy Common/DynamicAllocator.cpp makes from the library's
//	template can stand beside it; fn_emit_006fd030 in fn_006FD000.cpp makes that unit emit it.
#if !defined( fn_006fd030_sort_h )
#define fn_006fd030_sort_h

#include <algorithm>
#include "Common/DynamicAllocator.h"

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
