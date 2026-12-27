#pragma once

#include <set>

#include "unsorted/fn_006dbcb0_Value.h"
#include "unsorted/fn_006dc4c0_owner.h"

// HYPOTHESIS: the tree 0x006dd420 erases one element of; the original's key and compare are not
// shown by the erase.
// MATCH-ONLY: its iterator's _Inc, by the copy the original calls.
typedef std::set<fn_006dbcb0_Value>::_Imp fn_006dd420_tree;
template<> inline void fn_006dd420_tree::iterator::_Inc()
{
	( (fn_006dc4c0_owner *)this )->fn_006dc4c0();
}
template<> fn_006dd420_tree::iterator fn_006dd420_tree::erase( iterator _P );
// HYPOTHESIS: the insert step 0x006dd980 as this tree's: its node too keeps the colour byte after a
// value of 0x20 bytes.
template<> fn_006dd420_tree::iterator fn_006dd420_tree::_Insert( _Nodeptr _X, _Nodeptr _Y, const fn_006dbcb0_Value& _V );
