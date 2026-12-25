// Unit:      unsorted/fn_005B286E.cpp
// Functions: 0x005b286e to 0x005b2d56, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <stdlib.h>

#include "unsorted/nAsyncMapProcedures__tRandomNews.h"
#include "unsorted/tHexPoint.h"
#include "unsorted/fn_005b789c_owner.h"
#include "unsorted/fn_005b78b9_owner.h"

// HYPOTHESIS: the owner of 0x005bac96 is unknown; it is taken to return a point by its index.
class fn_005bac96_owner
{
public:
	tHexPoint fn_005bac96( int index );
};

// FUNCTION: STARFLEETOP 0x005b2d2c
tHexPoint nAsyncMapProcedures::tRandomNews::fn_005b2d2c()
{
	return ( (fn_005bac96_owner*)field_48 )->fn_005bac96( rand() % 16 );
}

// FUNCTION: STARFLEETOP 0x005b2d56
tHexPoint nAsyncMapProcedures::tRandomNews::fn_005b2d56()
{
	return tHexPoint(
		(unsigned int)rand() % ( (fn_005b789c_owner*)field_48 )->fn_005b789c(),
		(unsigned int)rand() % ( (fn_005b78b9_owner*)field_48 )->fn_005b78b9() );
}
