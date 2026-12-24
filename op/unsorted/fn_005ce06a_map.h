//	fn_005ce06a_map.h: the map whose assignment is 0x005ce06a.
// Evidence:  calls (original name and file unknown)

#ifndef fn_005ce06a_map_h
#define fn_005ce06a_map_h 1

#include "unsorted/fn_005cd4b1_tree.h"

// HYPOTHESIS: the assignment of the map over that tree: the comparison byte is at +1, the head
// node at +4, and 0x005ce0a0 copies the other tree's nodes.
struct fn_005ce06a_map
{
	fn_005ce06a_map& fn_005ce06a( const fn_005ce06a_map& other );
	void fn_005ce0a0( const fn_005ce06a_map& other );

	char m_00;
	char m_comp;
	fn_005cd4b1_node* m_head;
};

#endif // fn_005ce06a_map_h
