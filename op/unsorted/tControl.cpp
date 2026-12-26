// Unit:      unsorted/tControl.cpp
// Functions: 0x004c08f9 to 0x004c096f, 9 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tControl.h"

// The destructor is inline, as the units of the derived controls also expand it.
// FUNCTION: STARFLEETOP 0x004c096f
// FUNCTION: STARFLEETOP 0x004c0861
inline tControl::~tControl()
{
	fn_00686060();
}

// MATCH-ONLY: never called; makes VC6 emit the destructor above out of line.
#pragma inline_depth( 0 )
void fn_004c0861_use( tControl *control )
{
	control->tControl::~tControl();
}
#pragma inline_depth()

// FUNCTION: STARFLEETOP 0x004c08f9
int tControl::vfunction20()
{
	return field_70;
}

// FUNCTION: STARFLEETOP 0x004c08fd
void tControl::vfunction21( int n )
{
	field_70 = n;
}

// FUNCTION: STARFLEETOP 0x004c0907
void tControl::vfunction38( int param_2, int param_3 )
{
	// HYPOTHESIS: tMachine takes a tVisGroup; tControl does not derive from it in these headers.
	field_74.fn_0067f090( (tVisGroup *)this, param_2, param_3 );
}

// FUNCTION: STARFLEETOP 0x004c091b
void tControl::vfunction40()
{
	vfunction38( 0, 0 );
}

// FUNCTION: STARFLEETOP 0x004c0928
void tControl::vfunction12()
{
	vfunction38( 0xb, 0 );
}

// FUNCTION: STARFLEETOP 0x004c0935
void tControl::vfunction13()
{
	vfunction38( 0xc, 0 );
}

// FUNCTION: STARFLEETOP 0x004c0942
bool tControl::vfunction11()
{
	return !vfunction14() && ( field_40 & 1 );
}

// FUNCTION: STARFLEETOP 0x004c095a
void tControl::vfunction30()
{
	// HYPOTHESIS: tMachine takes a tVisGroup, as in slot 38 above.
	field_74.fn_0067f400( (tVisGroup *)this );
	tObjBase::vfunction30();
}
