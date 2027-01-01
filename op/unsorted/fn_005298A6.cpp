// Unit:      unsorted/fn_005298A6.cpp
// Functions: 0x005298a6 to 0x00529937, 4 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include <xstring>

#include "unsorted/fn_005298A6.h"
// The classes are declared there; empty lines keep the line numbers.

#include <stdlib.h>

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose empty destructor is folded to 0x004bd431;
// no code names the object or its class.
// FUNCTION: STARFLEETOP 0x0052989a
void fn_0052989a()
{
	atexit( fn_004bd431 );
}

// FUNCTION: STARFLEETOP 0x005298a6
fn_005298a6_Object::fn_005298a6_Object()
	: m_field0(0), m_field4(0)
{
}







// FUNCTION: STARFLEETOP 0x005298b0
fn_005298b0_Object::fn_005298b0_Object()
	: m_field0(0), m_field4(-1)
{
}

// HYPOTHESIS: a second constructor of the same class; it fills the same words and string.
// FUNCTION: STARFLEETOP 0x005298d0
fn_005298b0_Object::fn_005298b0_Object(int field0, int field4, int field8,
	std::basic_string<char, std::char_traits<char>, std::allocator<char> > fieldC)
	: m_field0(field0), m_field4(field4), m_field8(field8), m_fieldC(fieldC)
{
}

// HYPOTHESIS: a member of the same class; it compares the two words the constructor sets.
// FUNCTION: STARFLEETOP 0x00529937
bool fn_005298b0_Object::fn_00529937(const fn_005298b0_Object& other) const
{
	if (m_field0 == other.m_field0 && m_field4 == other.m_field4)
		return true;
	return false;
}
