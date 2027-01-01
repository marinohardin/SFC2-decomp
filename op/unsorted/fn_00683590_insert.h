#pragma once

#include "unsorted/fn_00678ea0_tree.h"

// HYPOTHESIS: the tree of a map keyed by tString with a four-byte mapped value, with the library's two
// inserts and its _Insert. Written on the tree of the map of ints, which has others: its plain insert is
// 0x00627a80 and its _Construct 0x00627f00, where these three call 0x0067c4d0. 0x00683400 fills the map
// at +0x10 of c_00678500 with the insert next to a given place; the mapped type is not known.
struct fn_00683590_insert : public fn_006373b0_tree
{
	_Pairib	fn_00682c10( const value_type& _V );	// the plain insert
	iterator	fn_00683590( iterator _P, const value_type& _V );	// the insert next to a given place
	iterator	fn_00682ed0( _Nodeptr _X, _Nodeptr _Y, const value_type& _V );	// the tree's _Insert
};
