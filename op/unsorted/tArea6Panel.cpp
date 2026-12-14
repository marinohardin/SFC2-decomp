// Unit:      unsorted/tArea6Panel.cpp
// Functions: 0x0048ef5e to 0x0048f0bb, 8 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tArea6Panel.h"
#include "unsorted/fn_004D3143.h"

// HYPOTHESIS: the type; the constructor clears it.
extern int g_00917084;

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
