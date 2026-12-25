// Unit:      unsorted/fn_005A08CB.cpp
// Functions: 0x005a08cb to 0x005a0dc9, 6 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <vector>

#include "unsorted/tShip.h"
#include "unsorted/c_0054626d.h"

// HYPOTHESIS: the class is not identified; 0x005a08cb keeps its this for 0x005a08f2. The element
// is taken to be tShip from its 0x434-byte stride.
class fn_005a08cb_owner
{
public:
	void fn_005a08cb( const std::vector< tShip >& ships );
	void fn_005a08f2( const tShip& ship );
};

// FUNCTION: STARFLEETOP 0x005a08cb
void fn_005a08cb_owner::fn_005a08cb( const std::vector< tShip >& ships )
{
	for( std::vector< tShip >::const_iterator it = ships.begin(); it != ships.end(); ++it )
		fn_005a08f2( *it );
}

// HYPOTHESIS: no caller is known, so the class is not identified; it keeps a flag byte at +0x7d.
class fn_005a0994_owner
{
public:
	void fn_005a0994( c_0054626d* object );

	char field_00[0x7d];
	bool field_7d;
};

// FUNCTION: STARFLEETOP 0x005a0994
void fn_005a0994_owner::fn_005a0994( c_0054626d* object )
{
	if( object->fn_0054626d() )
		field_7d = true;
}
