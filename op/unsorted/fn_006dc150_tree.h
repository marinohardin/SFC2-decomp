//	fn_006dc150_tree.h: the tree whose range erase unsorted/fn_006DC000.cpp holds.
// Evidence:  calls (original file unknown)

#ifndef fn_006dc150_tree_h
#define fn_006dc150_tree_h 1

#include <map>

// MATCH-ONLY: declared as a specialization, so that VC6 calls the range erase (0x006dc150) and emits
// no copy of it. HYPOTHESIS: the map's types, from the library name of that function.
typedef std::map< long, long >::_Imp fn_006dc150_tree;
template<> fn_006dc150_tree::iterator fn_006dc150_tree::erase( iterator _F, iterator _L );

#endif	// fn_006dc150_tree_h
