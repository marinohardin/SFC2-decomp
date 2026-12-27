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

// The implicit constructor; the function below makes this unit emit it.
// FUNCTION: STARFLEETOP 0x004a46e6 ??0?$tValue@M@@QAE@XZ

// MATCH-ONLY: never called; makes this unit emit the constructor above; not a function of the
// original.
#pragma inline_depth( 0 )
tValue<float> *fn_emit_004a46e6()
{
	return new tValue<float>;
}
#pragma inline_depth()

// FUNCTION: STARFLEETOP 0x004a46f8
void tValueIntStat::vfunction2( tInternalStat param_1 )
{
	m18 = param_1;
	fn_006712c0( 3, 0 );
}
