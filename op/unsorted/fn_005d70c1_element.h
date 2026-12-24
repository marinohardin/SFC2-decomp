//	fn_005d70c1_element.h: the element and the predicate of the sort at 0x005d70c1.
// Evidence:  calls (original name and file unknown)

#ifndef fn_005d70c1_element_h
#define fn_005d70c1_element_h 1

#include <algorithm>
#include "unsorted/fn_0045e63a_record.h"

// HYPOTHESIS: a 0x18c-byte element; its copy constructor is the one the symbol table has at
// 0x004614d3, a body its class shares, and the class is not identified. 0x005d7268 assigns and
// destroys it as the campaign record.
// MATCH-ONLY: novtable, as the record.
class __declspec(novtable) fn_005d70c1_element;

class fn_005d70c1_element : public fn_0045e63a_record
{
public:
	fn_005d70c1_element( const fn_005d70c1_element& other );
};

// HYPOTHESIS: the library's sort with a predicate (<algorithm>), the predicate taken to be a
// function pointer; the helpers are 0x005d72db, 0x005d7159 and 0x005d7268.
typedef bool (*fn_005d70c1_predicate)( const fn_005d70c1_element&, const fn_005d70c1_element& );

// Defined in unsorted/fn_005D7000.cpp.
namespace std
{
template<> void _Sort_0( fn_005d70c1_element* _F, fn_005d70c1_element* _L, fn_005d70c1_predicate _P, fn_005d70c1_element* );
// Defined in unsorted/fn_005D7159.cpp.
template<> void _Unguarded_insert( fn_005d70c1_element* _L, fn_005d70c1_element _V, fn_005d70c1_predicate _P );
}

#endif
