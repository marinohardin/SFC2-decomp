// Unit:      unsorted/fn_00533000.cpp
// Functions: 0x00533b23 to 0x00533efc, 12 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_005fb14e_tree.h"
#include "unsorted/fn_00533b23_elem.h"
#include <map>
#include <string>

// HYPOTHESIS: the class is not known; only the string it compares, at +0x18, is declared.
class fn_00533b53_owner
{
public:
	int fn_00533b53(const std::string& aName);

	char		field_00[0x18];
	std::string	field_18;
};

// FUNCTION: STARFLEETOP 0x00533b23
fn_00533b23_elem::fn_00533b23_elem(const fn_00533b23_elem& other)
{
	field_0 = other.field_0;
	field_4 = other.field_4;
	field_8 = other.field_8;
}

// FUNCTION: STARFLEETOP 0x00533b53
int fn_00533b53_owner::fn_00533b53(const std::string& aName)
{
	return field_18 == aName;
}

// HYPOTHESIS: a map from a character to a word; only the key's size and the zero the value starts
// with are known.
// MATCH-ONLY: written as a specialization so the library's body sits in this unit.
typedef std::map<char, int> fn_00533ce4_map;

// FUNCTION: STARFLEETOP 0x00533ce4
template<> int& fn_00533ce4_map::operator[](const char& _Kv)
{
	iterator _P = insert(value_type(_Kv, int())).first;
	return ((*_P).second);
}

// MATCH-ONLY: never read; the address taken makes VC6 emit the inline member above out of line.
int& (fn_00533ce4_map::*g_fn_00533ce4)(const char&) = &fn_00533ce4_map::operator[];

// HYPOTHESIS: the tree of 0x0055dd78, from the _Init it calls (0x0055fd14).
typedef fn_0055dd78_tree fn_00533da0_tree;

// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x00533da0
template<> fn_00533da0_tree::_Tree( const fn_0055dd78_less& _Parg, bool _Marg, const std::allocator<int>& _Al )
	: allocator( _Al ), key_compare( _Parg ), _Multi( _Marg )
{
	_Init();
}

// MATCH-ONLY: never called; makes VC6 emit the constructor above out of line, and only that one of
// the tree's members.
#pragma inline_depth(0)
fn_00533da0_tree* fn_00533da0_use()
{
	return new fn_00533da0_tree( fn_0055dd78_less(), false, std::allocator<int>() );
}
#pragma inline_depth()
