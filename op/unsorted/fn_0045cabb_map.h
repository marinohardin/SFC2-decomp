//	fn_0045cabb_map.h: the specialization of std::map<int, int>'s constructor claimed in fn_0045C288.cpp.
// Evidence:  library (STL)

#ifndef fn_0045cabb_map_h
#define fn_0045cabb_map_h 1

#include <map>

#include "unsorted/fn_0042511e_tree.h"

// MATCH-ONLY: the tree's set-up is claimed as fn_0042511e_tree's (0x0042511e); inline, so that every
// unit's copy of the constructor below calls that body and no unit emits an _Init of its own.
template<> inline void std::map<int, int>::_Imp::_Init()
{
	((fn_0042511e_tree*)this)->fn_0042511e();
}

template<> std::map<int, int>::map(const std::less<int>&, const std::allocator<int>&);

#endif // fn_0045cabb_map_h
