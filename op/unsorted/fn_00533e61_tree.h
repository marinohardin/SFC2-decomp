//	fn_00533e61_tree.h: the tree of the map from a character to a string.
// Evidence:  calls (original name and file unknown)

#ifndef fn_00533e61_tree_h
#define fn_00533e61_tree_h 1

#include <map>
#include <string>

// HYPOTHESIS: the tree under the map of 0x00533d0d, from the insert it calls (0x00533e61).
typedef std::_Tree<char, std::pair<const char, std::string>, std::map<char, std::string>::_Kfn, std::less<char>, std::allocator<std::string> > fn_00533e61_tree;

// MATCH-ONLY: specializations, so that each body sits in one unit: unsorted/fn_00533000.cpp and
// unsorted/fn_00534000.cpp.
template<> fn_00533e61_tree::_Pairib fn_00533e61_tree::insert( const value_type& _V );	// 0x00533e61
template<> fn_00533e61_tree::iterator fn_00533e61_tree::_Insert( _Nodeptr _X, _Nodeptr _Y, const _Ty& _V );	// 0x00534040

#endif	// fn_00533e61_tree_h
