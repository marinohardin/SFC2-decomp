// Unit:      unsorted/fn_005297A0.cpp
// Functions: 0x005297a0 to 0x005297a0, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tSetupScript.h"
#include <stdlib.h>
#include "Tiger/tvectormath.h"

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global; 0x004bd431 is its destructor wrapper.
// FUNCTION: STARFLEETOP 0x0052977d
void fn_0052977d()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: a matrix that starts as identity; its name is not known.
// FUNCTION: STARFLEETOP 0x0052978e
tMatrix g_0096ed18;

// FUNCTION: STARFLEETOP 0x005297a0
fn_0052b2d1_Member::fn_0052b2d1_Member()
{
	m_0.reserve( 80 );
	m_14f8.reserve( 80 );
	m_1508.reserve( 80 );
	for( int i = 0; i < 3; i++ )
		m_110[i] = 0;
}
