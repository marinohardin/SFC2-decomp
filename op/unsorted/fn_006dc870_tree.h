//	fn_006dc870_tree.h: the tree whose erase (0x006dc870) and insert step (0x006ddbd0) stand in
//	unsorted/fn_006DC000.cpp and unsorted/fn_006DD000.cpp.
// Evidence:  the node of both keeps its colour byte after a value of 0x24 bytes

#ifndef fn_006dc870_tree_h
#define fn_006dc870_tree_h 1

#include <set>

#include "unsorted/fn_006dbd80_Value.h"

// HYPOTHESIS: 0x006ddbd0 is taken as the insert step of the tree 0x006dc870 erases from.
typedef std::set<fn_006dbd80_Value>::_Imp fn_006dc870_tree;
template<> fn_006dc870_tree::iterator fn_006dc870_tree::_Insert( _Nodeptr _X, _Nodeptr _Y, const fn_006dbd80_Value& _V );

#endif	// fn_006dc870_tree_h
