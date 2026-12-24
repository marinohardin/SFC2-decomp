// Unit:      unsorted/fn_005D7000.cpp
// Functions: 0x005d700c to 0x005d70c1, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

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

namespace std
{
template<> void _Insertion_sort_1( fn_005d70c1_element* _F, fn_005d70c1_element* _L, fn_005d70c1_predicate _P, fn_005d70c1_element* );
template<> void _Sort( fn_005d70c1_element* _F, fn_005d70c1_element* _L, fn_005d70c1_predicate _P, fn_005d70c1_element* );
template<> void _Unguarded_insert( fn_005d70c1_element* _L, fn_005d70c1_element _V, fn_005d70c1_predicate _P );

// MATCH-ONLY: written as a specialization so the body sits in this unit.
// FUNCTION: STARFLEETOP 0x005d70c1
template<> void _Sort_0( fn_005d70c1_element* _F, fn_005d70c1_element* _L, fn_005d70c1_predicate _P, fn_005d70c1_element* )
{
	if (_L - _F <= _SORT_MAX)
		_Insertion_sort(_F, _L, _P);
	else
	{
		_Sort(_F, _L, _P, (fn_005d70c1_element*)0);
		_Insertion_sort(_F, _F + _SORT_MAX, _P);
		for (fn_005d70c1_element* _M = _F + _SORT_MAX; _M != _L; ++_M)
			_Unguarded_insert(_M, fn_005d70c1_element(*_M), _P);
	}
}
}
