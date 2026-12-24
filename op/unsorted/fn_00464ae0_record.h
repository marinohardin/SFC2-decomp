#ifndef FN_00464AE0_RECORD_H
#define FN_00464AE0_RECORD_H

#include <algorithm>
#include <vector>

#include "unsorted/fn_004635ea_Object.h"

// HYPOTHESIS: a 0x100-byte record ordered as fn_004635ea_Object (the calls go to its operator<);
// the linker may have folded the comparisons of two record types.
struct fn_00464ae0_record
{
	bool operator<(const fn_00464ae0_record& other) const
	{
		return m00 < other.m00;
	}

	fn_004635ea_Object m00;
	char m50[0x100 - 0x50];
};

// The library's functions for this record that are defined as specializations: 0x004645d7 and
// 0x0046483a (unsorted/fn_00464000.cpp), 0x00464911, 0x00464a00 and 0x00464b6a
// (unsorted/fn_00464911.cpp).
template<> void std::vector< fn_00464ae0_record >::insert( iterator _P, size_type _M, const fn_00464ae0_record& _X );
namespace std
{
template<> void _Sort_0( fn_00464ae0_record* _F, fn_00464ae0_record* _L, fn_00464ae0_record* );
template<> void _Sort( fn_00464ae0_record* _F, fn_00464ae0_record* _L, fn_00464ae0_record* );
template<> void _Insertion_sort_1( fn_00464ae0_record* _F, fn_00464ae0_record* _L, fn_00464ae0_record* );
template<> fn_00464ae0_record* _Unguarded_partition( fn_00464ae0_record* _F, fn_00464ae0_record* _L, fn_00464ae0_record _Piv );
}

#endif
