//	fn_005af201_vector.h: the vectors whose push_back is 0x005af201 and 0x005af306.
// Evidence:  their claims in unsorted/fn_005AF000.cpp and the calls from 0x005aec54.

#if !defined( fn_005af201_vector_h )
#define fn_005af201_vector_h

#include <vector>

// HYPOTHESIS: the library's vector::push_back for two element types that are not identified
// (their insert( iterator, size_type, const T& ) is 0x005af5ae and 0x005af7d1).
// HYPOTHESIS: 0x20 bytes, as the stride of the insert at 0x005af5ae shows.
struct fn_005af201_element
{
	int field_00[8];
};

// Defined at its address in unsorted/fn_005AF000.cpp; the push_back calls it.
template<> void std::vector<fn_005af201_element>::insert( iterator _P, size_type _M, const fn_005af201_element& _X );

struct fn_005af306_element
{
	int field_00;
};

// Defined at its address in unsorted/fn_005AF000.cpp; the push_back calls it.
template<> void std::vector<fn_005af306_element>::insert( iterator _P, size_type _M, const fn_005af306_element& _X );

// MATCH-ONLY: a derived class stands for each instance, so that the library's push_back has
// source lines there without a use that only makes it emit.
class fn_005af201_vector : public std::vector< fn_005af201_element >
{
public:
	void push_back( const fn_005af201_element& _X );
};

class fn_005af306_vector : public std::vector< fn_005af306_element >
{
public:
	void push_back( const fn_005af306_element& _X );
};

#endif
