#ifndef FN_006C7260_LIST_H
#define FN_006C7260_LIST_H

#include "unsorted/fn_006c7260_node.h"

struct fn_006c7260_list;
typedef void (*fn_006c95c0_callback)( fn_006c7260_list *list, int result, void *param );
typedef void (*fn_006c8cf0_callback)( fn_006c7260_list *list, unsigned long address, char *text, void *param );

// Unit-local stand-in; the name is not known.
// HYPOTHESIS: the sizes of the texts at 0x160 and 0x260 are not known.
struct fn_006c7260_list
{
	int field_00;
	int field_04;
	char field_08[4];
	fn_006c8cf0_callback field_0c;
	fn_006c95c0_callback field_10;
	void *field_14;
	char field_18[0x148];
	char field_160[0x100];
	char field_260[0x124];
	fn_006c7260_node *field_384;
};

#endif
