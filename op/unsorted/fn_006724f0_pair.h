//	fn_006724f0_pair.h: the pair of an iterator and a bool (0x006724f0) the original's trees share.

#ifndef fn_006724f0_pair_h
#define fn_006724f0_pair_h 1

#include "unsorted/fn_006dc5c0_tree.h"

// MATCH-ONLY: picks the constructor below that VC6 expands.
enum fn_006724f0_eInline { fn_006724f0_inline };

// MATCH-ONLY: declared as a specialization, so that VC6 calls it and emits no copy of it.
namespace std
{
	template<> struct pair<fn_006dc5c0_tree::iterator, bool>
	{
		pair( const fn_006dc5c0_tree::iterator & _V1, const bool & _V2 );
		// MATCH-ONLY: the same constructor where the original expanded it (0x00614630, 0x006e39e0).
		pair( const fn_006dc5c0_tree::iterator & _V1, const bool & _V2, fn_006724f0_eInline ) : first( _V1 ), second( _V2 ) {}

		fn_006dc5c0_tree::iterator first;
		bool second;
	};
}
typedef std::pair<fn_006dc5c0_tree::iterator, bool> fn_006724f0_pair;

#endif	// fn_006724f0_pair_h
