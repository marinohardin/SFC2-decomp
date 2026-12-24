// Unit:      unsorted/fn_0050D000.cpp
// Functions: 0x0050d0fa to 0x0050deb5, 22 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Tiger/tbasicfile.h"

// FUNCTION: STARFLEETOP 0x0050d976
void fn_0050d976( tBasicFile *param_1, unsigned short param_2 )
{
	char buffer[512];

	while ( param_2 )
	{
		unsigned long count = param_2;
		if ( count > 512 )
			count = 512;
		param_1->mRead( buffer, count );
		param_2 -= count;
	}
}

// HYPOTHESIS: a tree-node allocator, as 0x0052090a, for a node of 0x2c bytes.
// FUNCTION: STARFLEETOP 0x0050de91
int* __stdcall fn_0050de91(int* a, int* b)
{
	int* node = (int*)operator new(0x2c);
	node[0] = (int)(a ? a : node);
	node[1] = (int)(b ? b : node);
	return node;
}
