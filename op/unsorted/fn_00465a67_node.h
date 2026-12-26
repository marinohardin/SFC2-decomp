//	fn_00465a67_node.h: a node of the network control's session list.
// Evidence:  calls (original name and file unknown); 0x00465d0d and 0x00474887 walk the list

#ifndef fn_00465a67_node_h
#define fn_00465a67_node_h 1

#include "unsorted/fn_004309ad_Object.h"

// HYPOTHESIS: a node of the list fn_00432cce returns: the next node, a session's name and two
// numbers of its record.
struct fn_00465a67_node
{
	fn_00465a67_node	*next;
	char				name[0xdc - 0x4];
	short				field_0xdc;
	short				field_0xde;
	fn_004309ad_Object	field_0xe0;	// the session's settings
};

#endif	// fn_00465a67_node_h
