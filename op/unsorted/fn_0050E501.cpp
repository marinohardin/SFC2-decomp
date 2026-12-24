// Unit:      unsorted/fn_0050E501.cpp
// Functions: 0x0050e501 to 0x0050e524, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: the classes are unknown; a chain of objects linked through the word at +0x4, deleted
// through their first virtual (slot 0 with the delete flag), held by an owner whose first word is
// the head (0x0050e501), whose other member pushes a link onto one of two chains (0x0050e524).
#include "unsorted/fn_0050e501_owner.h"

















// FUNCTION: STARFLEETOP 0x0050e501
void fn_0050e501_owner::fn_0050e501()
{
	fn_0050e501_node* node = head;
	if( node )
	{
		fn_0050e501_node* following;
		do
		{
			following = node->next;
			delete node;
			node = following;
		} while( following );
	}
	head = 0;
}

// FUNCTION: STARFLEETOP 0x0050e524
void fn_0050e501_owner::fn_0050e524( fn_0050e501_owner* owner, fn_0050e501_node* node, bool atBack )
{
	if( atBack )
	{
		fn_0050e501_node* previous = owner->back;
		if( previous )
		{
			node->next = previous;
		}
		owner->back = node;
	}
	else
	{
		fn_0050e501_node* previous = owner->front;
		if( previous )
		{
			node->next = previous;
		}
		owner->front = node;
	}
}
