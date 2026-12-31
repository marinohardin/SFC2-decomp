// Unit:      unsorted/fn_0052AFE4.cpp
// Functions: 0x0052afe4 to 0x0052afe4, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_0052afe4_Object.h"
#include <stdlib.h>

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose empty destructor is folded to 0x004bd431;
// no code names the object or its class.
// FUNCTION: STARFLEETOP 0x0052afd8
void fn_0052afd8()
{
	atexit( fn_004bd431 );
}




















// FUNCTION: STARFLEETOP 0x0052afe4
fn_0052afe4_Object& fn_0052afe4_Object::operator=(const fn_0052afe4_Object& other)
{
	m_field4.fn_0052b011(other.m_field4);
	m_field20 = other.m_field20;
	m_field24 = other.m_field24;
	m_field28 = other.m_field28;
	return *this;
}
