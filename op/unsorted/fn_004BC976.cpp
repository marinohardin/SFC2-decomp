// Unit:      unsorted/fn_004BC976.cpp
// Functions: 0x004bc976 to 0x004bc9a7, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <string.h>

#include "unsorted/tTacticalSubStateMan.h"

extern int g_0091a1e0;

// HYPOTHESIS: a node of the list at 0x0091a1e0: its fourth virtual returns its name and the word
// after the vtable pointer links the next node.
class fn_004bc976_Node
{
public:
	virtual void vfunction1();
	virtual void vfunction2();
	virtual void vfunction3();
	virtual const char *vfunction4();

	fn_004bc976_Node *field_04;
};

// FUNCTION: STARFLEETOP 0x004bc976
void *tTacticalSubStateMan::vfunction5( int param_1 )
{
	for ( fn_004bc976_Node *node = (fn_004bc976_Node *)g_0091a1e0; node; node = node->field_04 )
	{
		if ( stricmp( (const char *)param_1, node->vfunction4() ) == 0 )
			return node;
	}
	return 0;
}
