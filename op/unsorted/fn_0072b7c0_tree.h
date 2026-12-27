#pragma once

#include <set>

#include "unsorted/fn_00725570_owner.h"
#include "unsorted/fn_0072bba0_Tree.h"

// HYPOTHESIS: the library's single-element tree erase, for the tree of that value; the original's
// key and compare are not shown by the erase.
typedef std::set<fn_0072a340_Value>::_Imp fn_0072b7c0_tree;

// MATCH-ONLY: its iterator's _Inc, by the name of the original's copy.
template<> inline void fn_0072b7c0_tree::iterator::_Inc()
{
	( (fn_00725570_owner *)this )->fn_00725570();
}

// MATCH-ONLY: declared as a specialization, so that VC6 calls it and emits no copy of it.
template<> fn_0072b7c0_tree::iterator fn_0072b7c0_tree::erase( iterator _P );

// MATCH-ONLY: the library member claimed at 0x0072b7c0, by a name of its own: named as the library's, VC6 would emit a second copy here.
struct fn_0072b7c0_owner { fn_0072b7c0_tree::iterator fn_0072b7c0( fn_0072b7c0_tree::iterator _P ); };
