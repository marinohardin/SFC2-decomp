// Unit:      unsorted/fn_004F2000.cpp
// Functions: 0x004f22ea to 0x004f22ea, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: the static is built out of line by 0x0040ce21 from the string "Slam!!!!!1"; its
// destructor is empty (the atexit stub at 0x004f234d is a bare ret).
class fn_004f22ea_static
{
public:
	fn_004f22ea_static( const char *name );
	~fn_004f22ea_static() {}
};

#include "unsorted/tFx_ESGImpact.h"

// HYPOTHESIS: the return type; the object built is a tFx_ESGImpact.
class fn_004f22ea_object;




// FUNCTION: STARFLEETOP 0x004f22ea
fn_004f22ea_object *fn_004f22ea( float value )
{
	static fn_004f22ea_static sound( "Slam!!!!!1" );
	return (fn_004f22ea_object *)new tFx_ESGImpact( value );
}

// The exit destructor of `sound`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004f234d _$E2
