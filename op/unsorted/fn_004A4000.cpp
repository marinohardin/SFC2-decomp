// Unit:      unsorted/fn_004A4000.cpp
// Functions: 0x004a46cd to 0x004a46f8, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tShadowBase.h"

// HYPOTHESIS: the owner is unknown: a value object holding a long; the function sets it and
// returns the object.
class fn_004a46cd_object : public tValue<long>
{
public:
	fn_004a46cd_object &fn_004a46cd( long value );
};

// FUNCTION: STARFLEETOP 0x004a46cd
fn_004a46cd_object &fn_004a46cd_object::fn_004a46cd( long value )
{
	m18 = value;
	fn_006712c0( 3, 0 );
	return *this;
}

// FUNCTION: STARFLEETOP 0x004a46f8
void tValueIntStat::vfunction2( tInternalStat param_1 )
{
	m18 = param_1;
	fn_006712c0( 3, 0 );
}
