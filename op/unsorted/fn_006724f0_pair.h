//	fn_006724f0_pair.h: the pair of an iterator and a bool whose constructor (STARFLEETOP 0x006724f0)
//	the original shares, folded, between its trees.

#ifndef fn_006724f0_pair_h
#define fn_006724f0_pair_h

#pragma once

#include "unsorted/fn_006dc5c0_tree.h"

// MATCH-ONLY: declared as a specialization, so that VC6 calls it and emits no copy of it.
namespace std
{
	template<> struct pair<fn_006dc5c0_tree::iterator, bool>
	{
		pair( const fn_006dc5c0_tree::iterator & _V1, const bool & _V2 );
		// MATCH-ONLY: the same constructor where the original expands it (0x006e39e0).
		pair( const fn_006dc5c0_tree::iterator & _V1, const bool & _V2, int ) : first( _V1 ), second( _V2 ) {}

		fn_006dc5c0_tree::iterator first;
		bool second;
	};
}
typedef std::pair<fn_006dc5c0_tree::iterator, bool> fn_006724f0_pair;

#endif
