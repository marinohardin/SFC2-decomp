//	fn_0047935a_tree.h: the tree of std::map<int, tString> and its clear.
// Evidence:  calls (original name and file unknown)

#ifndef fn_0047935a_tree_h
#define fn_0047935a_tree_h 1

#include <map>
#include "Tiger/tstring.h"
#include "unsorted/fn_00424ea9_map.h"

// HYPOTHESIS: the tree of a std::map<int, tString>; its range erase is out of line at 0x00424f9b.
typedef std::map<int, tString>::_Imp fn_0047935a_tree;

// FUNCTION: STARFLEETOP 0x0047935a
template<> inline void fn_0047935a_tree::clear()
{
	// MATCH-ONLY: called by the name it is claimed under, so that no copy of the erase is made here.
	fn_00424ea9_map* map = (fn_00424ea9_map*)this;
	map->fn_00424f9b( fn_00424ea9_map::iterator( map->fHead->left ), fn_00424ea9_map::iterator( map->fHead ) );
}

#endif // fn_0047935a_tree_h
