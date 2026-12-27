//	fn_006724f0_pair.h: the pair of an iterator and a bool whose constructor (0x006724f0) the
//	original shares between its trees.

#ifndef fn_006724f0_pair_h
#define fn_006724f0_pair_h 1

#include <utility>

#include "unsorted/fn_006dc5c0_tree.h"

// MATCH-ONLY: declared as a specialization, so that VC6 calls the constructor and emits no copy of it.
namespace std
{
	template<> struct pair<fn_006dc5c0_tree::iterator, bool>
	{
		pair( const fn_006dc5c0_tree::iterator & _V1, const bool & _V2 );

		fn_006dc5c0_tree::iterator first;
		bool second;
	};
}
typedef std::pair<fn_006dc5c0_tree::iterator, bool> fn_006724f0_pair;

#endif	// fn_006724f0_pair_h
