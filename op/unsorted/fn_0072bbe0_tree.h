//	fn_0072bbe0_tree.h: the tree of the directory's map of names, whose _Insert is 0x0072bbe0 and whose
//	iterator's _Dec is 0x0072be90; both are in unsorted/fn_0072B000.cpp.
// Evidence:  calls (0x0072d060 constructs the map's pair, 0x00715c00 orders its names)

#ifndef fn_0072bbe0_tree_h
#define fn_0072bbe0_tree_h 1

#include <functional>
#include <map>

#include "unsorted/nSwitch__tUniqueName.h"

class fn_00727a40_owner;

typedef std::map< nSwitch::tUniqueName, fn_00727a40_owner* >::_Imp fn_0072bbe0_tree;

// MATCH-ONLY: declared as specializations, so that VC6 calls them and emits no copy of them.
template<> fn_0072bbe0_tree::iterator fn_0072bbe0_tree::_Insert( _Nodeptr _X, _Nodeptr _Y, const value_type& _V );
template<> void fn_0072bbe0_tree::iterator::_Dec();

// The library's _Construct for that pair, claimed in unsorted/fn_0072D000.cpp.
namespace std
{
template<> void _Construct( fn_0072bbe0_tree::value_type* _P, const fn_0072bbe0_tree::value_type& _V );
}

#endif	// fn_0072bbe0_tree_h
