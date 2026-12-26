//	fn_0042c4ac_map.h: the lower bound of std::map< std::pair< int, int >, bool > (0x0042c4ac).
// Evidence:  library (STL)

#ifndef fn_0042c4ac_map_h
#define fn_0042c4ac_map_h 1

#include <map>

#include "unsorted/fn_0042c4ac_Tree.h"

// MATCH-ONLY: _Lbound is claimed as fn_0042c4ac_Tree's; inline and shared, so that every unit's
// copy of the map's find (0x0042b1d3) calls that body and no unit emits an _Lbound of its own.
template<> inline std::map< std::pair< int, int >, bool >::_Imp::_Nodeptr std::map< std::pair< int, int >, bool >::_Imp::_Lbound( const std::pair< int, int >& _Kv ) const
{
	return (_Nodeptr)( (const fn_0042c4ac_Tree*)this )->fn_0042c4ac( (const fn_0042c4ac_Key&)_Kv );
}

#endif // fn_0042c4ac_map_h
