// Unit:      unsorted/fn_00533000.cpp
// Functions: 0x00533b23 to 0x00533efc, 12 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <map>
#include "unsorted/fn_00533b23_elem.h"

// FUNCTION: STARFLEETOP 0x00533b23
fn_00533b23_elem::fn_00533b23_elem(const fn_00533b23_elem& other)
{
	field_0 = other.field_0;
	field_4 = other.field_4;
	field_8 = other.field_8;
}

// HYPOTHESIS: a std::map<int, int>, from the _Init it calls (0x0055fd14).
typedef std::map<int, int>::_Imp fn_00533da0_tree;

// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x00533da0
template<> fn_00533da0_tree::_Tree( const std::less<int>& _Parg, bool _Marg, const std::allocator<int>& _Al )
	: allocator( _Al ), key_compare( _Parg ), _Multi( _Marg )
{
	_Init();
}

// MATCH-ONLY: never called; makes VC6 emit the constructor above out of line, and only that one of
// the tree's members.
#pragma inline_depth(0)
fn_00533da0_tree* fn_00533da0_use()
{
	return new fn_00533da0_tree( std::less<int>(), false, std::allocator<int>() );
}
#pragma inline_depth()
