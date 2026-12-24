// Unit:      unsorted/tHexPoint.cpp
// Functions: 0x005b693b to 0x005b6a36, 8 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)
#include "unsorted/tHexPoint.h"

// FUNCTION: STARFLEETOP 0x005b6973
tHexPoint::tHexPoint(const tHexPoint &other)
{
	*this = other;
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
