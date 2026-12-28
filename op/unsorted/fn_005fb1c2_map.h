//	fn_005fb1c2_map.h: the insert of std::map<int, int>, 0x005fb1c2.
// Evidence:  library (STL)

#ifndef fn_005fb1c2_map_h
#define fn_005fb1c2_map_h 1

#include <map>

#include "unsorted/tObject_00479331.h"

// The game's out-of-line copy of the library's std::map insert, for the map of two 4-byte types.
// HYPOTHESIS: the map is the one of 0x005fb00a; 0x0057f946 is its tree's insert.
// MATCH-ONLY: an inline specialization, so that every unit that emits it compiles the same copy (VC6
// emits one in each unit that uses the map, whatever is declared). The cast names the tree insert
// 0x0057f946 by its one declaration, so that no unit emits a copy of that.
// FUNCTION: STARFLEETOP 0x005fb1c2
template<> inline std::map<int, int>::_Pairib std::map<int, int>::insert( const value_type& _X )
{
	fn_00479331_result _Ans = reinterpret_cast<tObject_00479331*>( &_Tr )->fn_0057f946( *(const fn_00479331_value*)&_X );
	return ( _Pairib( *(iterator*)&_Ans.first, _Ans.second ) );
}

#endif	// fn_005fb1c2_map_h
