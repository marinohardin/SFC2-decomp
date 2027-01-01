//	fn_0045cabb_map.h: the specialization of std::map<long, int>'s constructor claimed in fn_0045C288.cpp.
// Evidence:  library (STL)

#ifndef fn_0045cabb_map_h
#define fn_0045cabb_map_h 1

#include <map>

#include "unsorted/fn_0042511e_tree.h"

// MATCH-ONLY: the tree's set-up is claimed as fn_0042511e_tree's (0x0042511e); inline, so that every
// unit's copy of the constructor below calls that body and no unit emits an _Init of its own.
template<> inline void std::map<long, int>::_Imp::_Init()
{
	((fn_0042511e_tree*)this)->fn_0042511e();
}
template<> inline void std::map<int, int>::_Imp::_Init()
{
	((fn_0042511e_tree*)this)->fn_0042511e();
}

// HYPOTHESIS: the map the network commands are counted in (0x00459a74). It is not the chat controller's
// map<int, int>: each has a copy of the tree's destructor of its own (0x0045cb07, 0x005fb033). The code
// does not tell which of the two has int for both types; the key is long here, as 0x0045cade reads it.
template<> std::map<long, int>::map(const std::less<long>&, const std::allocator<int>&);

#endif // fn_0045cabb_map_h
