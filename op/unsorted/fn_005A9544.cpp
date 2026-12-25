// Unit:      unsorted/fn_005A9544.cpp
// Functions: 0x005a9544 to 0x005a9959, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <vector>
#include "unsorted/tMetaMapHex.h"
#include "unsorted/fn_005a9959_object.h"

// HYPOTHESIS: the class is not recovered; the function does not use this.
class fn_005a98e1_class
{
public:
	void fn_005a98e1( const tHexPoint& point, fn_005a9959_object* object );
};

// HYPOTHESIS: the cast: 0x005a9959 takes the address of the vector; its type is not recovered.
// FUNCTION: STARFLEETOP 0x005a98e1
void fn_005a98e1_class::fn_005a98e1( const tHexPoint& point, fn_005a9959_object* object )
{
	tMetaMapHex hex( false );
	hex.fn_0053a49c( point );
	object->fn_005a9959( (int)&hex.fn_00539ff1( -1, -1 ) );
}
