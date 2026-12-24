// Unit:      unsorted/fn_0058A000.cpp
// Functions: 0x0058a02f to 0x0058a0b9, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <map>
#include <string>

// HYPOTHESIS: a std::map<std::string, float>, from the _Init it calls (0x00485818).
typedef std::map<std::string, float>::_Imp fn_0058a0b9_tree;

// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x0058a0b9
template<> fn_0058a0b9_tree::_Tree( const std::less<std::string>& _Parg, bool _Marg, const std::allocator<float>& _Al )
	: allocator( _Al ), key_compare( _Parg ), _Multi( _Marg )
{
	_Init();
}

// MATCH-ONLY: makes VC6 emit the constructor above out of line.
template class std::_Tree<std::string, std::pair<const std::string, float>, std::map<std::string, float>::_Kfn, std::less<std::string>, std::allocator<float> >;
