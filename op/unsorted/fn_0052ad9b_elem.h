//	fn_0052ad9b_elem.h
//
#if !defined( fn_0052ad9b_elem_h )
#define fn_0052ad9b_elem_h 1

#include <vector>

#include "unsorted/fn_0052afe4_Object.h"

// HYPOTHESIS: the element of a vector; 0x2c bytes, with a virtual destructor, assigned by
// 0x0052afe4 and copy-constructed by 0x0052af73. Its name is not known.
struct fn_0052ad9b_elem
{
	virtual ~fn_0052ad9b_elem();
	// MATCH-ONLY: the assignment, called as the claim of its body declares it.
	fn_0052ad9b_elem& operator=( const fn_0052ad9b_elem& other )
	{
		((fn_0052afe4_Object*)this)->operator=( *(const fn_0052afe4_Object*)&other );
		return *this;
	}
	char pad04[0x28];
};

// Defined in unsorted/fn_0052A000.cpp; declared here so that they stay calls.
template<> std::vector< fn_0052ad9b_elem >::vector( const std::vector< fn_0052ad9b_elem >& _X );
template<> std::vector< fn_0052ad9b_elem >& std::vector< fn_0052ad9b_elem >::operator=( const std::vector< fn_0052ad9b_elem >& _X );

#endif
