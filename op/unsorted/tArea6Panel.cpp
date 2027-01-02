// Unit:      unsorted/tArea6Panel.cpp
// Functions: 0x0048ef5e to 0x0048f0bb, 8 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tArea6Panel.h"
#include "unsorted/fn_004D3143.h"
#include "unsorted/c_0046aa10_msg.h"

long fn_004d338b( long arg1 );

// The panel area 6 shows (0x0048f689 deletes it and stores the next one); the constructor clears it.
extern tArea6Panel *g_00917084;

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: shared shutdown callback registered at startup; its original name is unknown.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x0048ef3b
void fn_0048ef3b()
{
	atexit(fn_004bd431);
}

#include "Tiger/tvectormath.h"

// HYPOTHESIS: a global matrix at 0x00917040; its original name is unknown.
// FUNCTION: STARFLEETOP 0x0048ef4c
tMatrix g_00917040;

// FUNCTION: STARFLEETOP 0x0048ef5e
bool tArea6Panel::vfunction2( int n )
{
	if( fn_004d338b( 0x1009b ) >= n )
		return true;

	c_0046aa10_message msg;
	msg.id = n == 1 ? 0x1000f : 0x10010;
	fn_0046aa2b( &msg );
	return false;
}

// FUNCTION: STARFLEETOP 0x0048f07d
tArea6Panel::tArea6Panel()
{
	field_04 = 0;
	field_08 = 0;
	g_00917084 = 0;
}

// FUNCTION: STARFLEETOP 0x0048f094
// FUNCTION: STARFLEETOP 0x0048f0b0
tArea6Panel::~tArea6Panel()
{
	vfunction3();
}

// FUNCTION: STARFLEETOP 0x0048f0bb
void tArea6Panel::vfunction3()
{
	if( field_08 )
		fn_004d3340( field_08 );
	field_08 = 0;
	field_04 = 0;
}

// FUNCTION: STARFLEETOP 0x0048fb73
void tArea6Panel::vfunction4()
{
	if( field_08 )
	{
		fn_004d3331( field_08 );
		vfunction7();
	}
}
