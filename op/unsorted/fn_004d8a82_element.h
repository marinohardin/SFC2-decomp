//	fn_004d8a82_element.h: the record the sort at 0x004d8a82 orders.
// Evidence:  bytes (the copies and compares of 0x004d8999 to 0x004d8c10)

#ifndef fn_004d8a82_element_h
#define fn_004d8a82_element_h 1

#include <algorithm>

// HYPOTHESIS: a 16-byte record ordered by the float at its start; the types of the other members are
// not known.
struct fn_004d8a82_element
{
	// HYPOTHESIS: a constructor, declared because _Median returns its result as VC6 does for a class
	// that has one.
	fn_004d8a82_element() {}

	bool operator<( const fn_004d8a82_element& other ) const
	{
		return m00 < other.m00;
	}

	float m00;
	int m04;
	int m08;
	int m0c;
};

// The helpers claimed in unsorted/fn_004D8A82.cpp, declared for the other units that call them.
namespace std
{
template<> void _Sort( fn_004d8a82_element* _F, fn_004d8a82_element* _L, fn_004d8a82_element* );
template<> void _Insertion_sort_1( fn_004d8a82_element* _F, fn_004d8a82_element* _L, fn_004d8a82_element* );
}

#endif	// fn_004d8a82_element_h
