// Unit:      unsorted/tOscillatingAnimationIterator.cpp
// Functions: 0x005e1e50 to 0x005e1eb6, 5 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tOscillatingAnimationIterator.h"
// The classes are in unsorted/tOscillatingAnimationIterator.h; empty lines keep the line numbers.





















// FUNCTION: STARFLEETOP 0x005e1e50
tOscillatingAnimationIterator::tOscillatingAnimationIterator()
{
	m_04 = 0;
	m_08 = 0;
	m_0c = 0;
	m_10 = 0;
}

// FUNCTION: STARFLEETOP 0x005e1e70
// FUNCTION: STARFLEETOP 0x005e1e8c
tOscillatingAnimationIterator::~tOscillatingAnimationIterator()
{
}

// HYPOTHESIS: a member of this class (it lies in the class's unit range and writes its four dwords); parameter types.
// FUNCTION: STARFLEETOP 0x005e1e97
void tOscillatingAnimationIterator::fn_005e1e97(long a, long b, long c)
{
	m_10 = 1;
	m_04 = b;
	m_08 = a;
	m_0c = c;
}

// FUNCTION: STARFLEETOP 0x005e1eb6
void tOscillatingAnimationIterator::fn_005e1eb6()
{
	m_0c += m_10;
	if (m_0c == m_08)
		m_10 = -1;
	if (m_0c == m_04)
		m_10 = 1;
}
