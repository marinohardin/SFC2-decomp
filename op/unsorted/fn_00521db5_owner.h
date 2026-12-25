//	fn_00521db5_owner.h: the owner of 0x00521db5, a vector of eight-byte elements.
// Evidence:  accesses (original name and file unknown)

#ifndef fn_00521db5_owner_h
#define fn_00521db5_owner_h 1

#include <vector>

// HYPOTHESIS: the eight-byte element of the vector 0x00521db5 assigns to; 0x00521e22 copies it as
// two dwords. What they hold is not known.
struct fn_00521e22_elem
{
	int field_0;
	int field_4;
};

// Defined in unsorted/fn_00521D73.cpp; specialised here before its first use.
template<> void std::vector< fn_00521e22_elem >::insert( iterator _P, const_iterator _F, const_iterator _L );

struct fn_00521db5_owner {
	void fn_00521db5(int param_1, int param_2);
	// HYPOTHESIS: the owner is the vector itself; this forwards to its range insert (0x00521e22).
	void fn_00521e22(int a, int b, int c)
	{
		((std::vector< fn_00521e22_elem > *)this)->insert((fn_00521e22_elem *)a, (const fn_00521e22_elem *)b, (const fn_00521e22_elem *)c);
	}
	int field_0;
	int field_4;
	int field_8;
};

#endif // fn_00521db5_owner_h
