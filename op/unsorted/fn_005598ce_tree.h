//	fn_005598ce_tree.h: the clear of the tree of std::map<nDatabase::tID, double> (0x005598ce).
// Evidence:  calls (original file unknown)

#ifndef fn_005598ce_tree_h
#define fn_005598ce_tree_h 1

#include <map>
#include "Common/Database/DatabaseID.h"
#include "unsorted/fn_004859f4_tree.h"

typedef std::map< nDatabase::tID, double >::_Imp fn_005598ce_tree;

// The clear of the map's tree, over the range erase of fn_004859f4_tree.
// MATCH-ONLY: an inline specialization, so that every unit that calls it has the same copy.
// FUNCTION: STARFLEETOP 0x005598ce
template<> inline void fn_005598ce_tree::clear()
{
	fn_004859f4_tree* tree = (fn_004859f4_tree*)this;
	tree->fn_004859f4( tree->begin(), fn_004859f4_tree::iterator( tree->m_head ) );
}

#endif	// fn_005598ce_tree_h
