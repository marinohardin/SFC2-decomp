//	fn_005d70c1_element.h: the element and the predicate of the sort at 0x005d70c1.
// Evidence:  calls (original name and file unknown)

#ifndef fn_005d70c1_element_h
#define fn_005d70c1_element_h 1

#include <algorithm>

// HYPOTHESIS: a 0x18c-byte element; its copy constructor is the one the symbol table has at
// 0x004614d3, a body its class shares, and the class is not identified.
class fn_005d70c1_element
{
public:
	fn_005d70c1_element( const fn_005d70c1_element& other );
	// HYPOTHESIS: a destructor, as the original records the by-value argument's address.
	~fn_005d70c1_element();

	char field_0[ 0x18c ];
};

// HYPOTHESIS: the library's sort with a predicate (<algorithm>), the predicate taken to be a
// function pointer; the helpers are 0x005d72db, 0x005d7159 and 0x005d7268.
typedef bool (*fn_005d70c1_predicate)( const fn_005d70c1_element&, const fn_005d70c1_element& );

// Defined in unsorted/fn_005D7000.cpp.
namespace std
{
template<> void _Sort_0( fn_005d70c1_element* _F, fn_005d70c1_element* _L, fn_005d70c1_predicate _P, fn_005d70c1_element* );
}

#endif
