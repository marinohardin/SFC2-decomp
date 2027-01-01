#pragma once

#include "unsorted/fn_00678ea0_tree.h"

// HYPOTHESIS: the tree of a map keyed by tString with a four-byte mapped value, whose plain insert
// (0x00682c10) is called by its insert next to a given place (0x00683590). Written on the tree of the
// map of ints, whose own plain insert is 0x00627a80; the mapped type is not known.
struct fn_00683590_insert : public fn_006373b0_tree
{
	_Pairib	fn_00682c10( const value_type& _V );
	iterator	fn_00682ed0( _Nodeptr _X, _Nodeptr _Y, const value_type& _V );	// the tree's _Insert
};
