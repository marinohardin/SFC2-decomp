// Unit:      unsorted/fn_0040FE6C.cpp
// Functions: 0x0040fe6c to 0x0040fe6c, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)
#include <string.h>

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
