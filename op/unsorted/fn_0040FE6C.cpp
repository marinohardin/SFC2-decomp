// Unit:      unsorted/fn_0040FE6C.cpp
// Functions: 0x0040fe6c to 0x0040fe6c, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)
#include <string.h>
#include <stdlib.h>
#include "Tiger/tvectormath.h"

void fn_004bd431();

// HYPOTHESIS: the exit registration VC6 writes for a global object with an empty destructor
// (the lone `ret` at 0x004bd431). Written as a function: the object's empty initializer has no
// address of its own, so the definition cannot carry the claim.
// FUNCTION: STARFLEETOP 0x0040fe49
void fn_0040fe49()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: a global matrix (identity, 3x4); its name is not known.
// FUNCTION: STARFLEETOP 0x0040fe5a
tMatrix g_008e07e0;


// HYPOTHESIS: a node of a list the nodes' constructors link themselves into (0x0040fea0 stores
// its vtable and the previous head at +4); slot 2 gives the name, slot 1 is what a lookup returns.
class fn_0040fe6c_node
{
public:
	virtual void fn_slot0();
	virtual int fn_slot1();
	virtual const char *fn_slot2();

	fn_0040fe6c_node *field_0004;
};

extern fn_0040fe6c_node *g_008e07d8;

// FUNCTION: STARFLEETOP 0x0040fe6c
int fn_0040fe6c( const char *name )
{
	for ( fn_0040fe6c_node *node = g_008e07d8; node; node = node->field_0004 )
	{
		if ( stricmp( node->fn_slot2(), name ) == 0 )
			return node->fn_slot1();
	}
	return 0;
}
