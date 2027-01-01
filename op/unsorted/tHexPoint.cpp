// Unit:      unsorted/tHexPoint.cpp
// Functions: 0x005b693b to 0x005b6a36, 8 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)
#include "unsorted/tHexPoint.h"
#include "unsorted/fn_005b69e9_element.h"
#include "unsorted/tCurrentTime.h"

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005b692f
void fn_005b692f()
{
	atexit( fn_004bd431 );
}

// FUNCTION: STARFLEETOP 0x005b693b
tHexPoint::tHexPoint()
	: nDataStore::tStreamable(0)
{
	m_0c = -1;
	m_10 = -1;
}

// FUNCTION: STARFLEETOP 0x005b6973
tHexPoint::tHexPoint(const tHexPoint &other)
{
	*this = other;
}

// FUNCTION: STARFLEETOP 0x005b69b0
tHexPoint &tHexPoint::operator=(const tHexPoint &other)
{
	if (this != &other) {
		// MATCH-ONLY: the folded accessor is called under the class the symbol table names.
		m_0c = reinterpret_cast<tCurrentTime*>( const_cast<tHexPoint*>( &other ) )->fn_0055f269();
		m_10 = other.fn_005e8f21();
	}
	return *this;
}

// FUNCTION: STARFLEETOP 0x005b69d7
// MATCH-ONLY: the comparison (0x005b69e9) is called under the class the symbol table names.
bool tHexPoint::operator!=(const tHexPoint &other) const
{
	return ((fn_005b69e9_element*)const_cast<tHexPoint*>(this))->fn_005b69e9((int)&other) ? false : true;
}

// HYPOTHESIS: the word is the address of the tHexPoint to compare with, and the element is
// itself a tHexPoint (its two numbers at +0x0c and +0x10); the signature is the caller's.
// FUNCTION: STARFLEETOP 0x005b69e9
bool fn_005b69e9_element::fn_005b69e9(int value)
{
	const tHexPoint *point = (const tHexPoint *)value;
	if (field_00[3] == ((tCurrentTime *)value)->fn_0055f269() &&field_00[4] == point->fn_005e8f21())
		return true;
	return false;
}

// FUNCTION: STARFLEETOP 0x005b6a12
tHexPoint::tHexPoint(int x, int y)
	: nDataStore::tStreamable(0)
{
	m_0c = x;
	m_10 = y;
}

// FUNCTION: STARFLEETOP 0x005b6957
// FUNCTION: STARFLEETOP 0x005b6a36
tHexPoint::~tHexPoint()
{
}
