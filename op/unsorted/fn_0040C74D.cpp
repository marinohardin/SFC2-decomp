// Unit:      unsorted/fn_0040C74D.cpp
// Functions: 0x0040c74d to 0x0040c79c, 3 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_004bc976_Node.h"
#include "unsorted/tSSMan.h"

// HYPOTHESIS: the sub-states are the nodes of the list at 0x0091a1e0; slot 2 of the current one
// and slot 1 of the one to enter report whether to go on.
// FUNCTION: STARFLEETOP 0x0040c74d
void tSSMan::vfunction2(int param_1)
{
	fn_004bc976_Node *state = (fn_004bc976_Node *)vfunction3();
	if (!state || state->vfunction3())
	{
		fn_004bc976_Node *next = (fn_004bc976_Node *)vfunction5(param_1);
		if (next && next->vfunction2())
			vfunction4(next);
	}
}

// FUNCTION: STARFLEETOP 0x0040c78e
void fn_004bc976_Node::fn_0040c78e(fn_004bc976_Node **head)
{
	field_04 = *head;
	*head = this;
}

// HYPOTHESIS: a member of the list node: it takes this in ecx and walks the list by the word at
// +0x4.
// FUNCTION: STARFLEETOP 0x0040c79c
void fn_004bc976_Node::fn_0040c79c(fn_004bc976_Node **head)
{
	fn_004bc976_Node *previous = 0;
	for (fn_004bc976_Node *node = *head; node; node = node->field_04)
	{
		if (node == this)
		{
			if (previous)
				previous->field_04 = field_04;
			else
				*head = field_04;
			break;
		}
		previous = node;
	}
}
