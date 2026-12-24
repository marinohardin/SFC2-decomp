//	fn_005cd45b_elem.h: the 0x14-byte element of the vector of 0x005cd208.

#ifndef fn_005cd45b_elem_h
#define fn_005cd45b_elem_h 1

#include <vector>

#include "unsorted/fn_005ce06a_map.h"

// HYPOTHESIS: the 0x14-byte map that 0x005ccd56 destroys and 0x005ce06a assigns, as the element of
// a vector.
struct fn_005cd45b_elem
{
	fn_005cd45b_elem& operator=( const fn_005cd45b_elem& other )
	{
		((fn_005ce06a_map*)this)->fn_005ce06a( *(const fn_005ce06a_map*)&other );
		return *this;
	}

	char	m_00[0x14];
};

// The specializations of unsorted/fn_005CD000.cpp (0x005cd208 and 0x005cd45b).
template<> void std::vector< fn_005cd45b_elem >::insert( iterator _P, size_type _M, const fn_005cd45b_elem& _X );
template<> std::vector< fn_005cd45b_elem >::iterator std::vector< fn_005cd45b_elem >::erase( iterator first, iterator last );

#endif	// fn_005cd45b_elem_h
