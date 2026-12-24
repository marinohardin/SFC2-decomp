// Unit:      unsorted/fn_0045DEC8.cpp
// Functions: 0x0045dec8 to 0x0045df74, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <new>

#include "unsorted/tState_Campaign.h"
#include "unsorted/fn_0045e01d_object.h"

extern tState_Campaign g_0090bfd8;

// HYPOTHESIS: the owner is unknown; the function answers the address of the tState_Campaign global.
// FUNCTION: STARFLEETOP 0x0045dec8
tState_Campaign *fn_0045dec8()
{
	return &g_0090bfd8;
}

// FUNCTION: STARFLEETOP 0x0045dece
void c_0045dece::fn_0045dece(const char **name)
{
	if ((unsigned int)m_0c % 0x400 == 0 && (unsigned int)m_08 <= (unsigned int)(m_10 + 0x400) / 0x400)
		reinterpret_cast<fn_0045e01d_object *>(this)->fn_0045e01d(1);

	unsigned int off = m_0c != 0 ? m_0c : m_08 * 0x400;
	--off;
	unsigned int block = off / 0x400;
	if (m_04[block] == 0)
		m_04[block] = operator new(0x400 * sizeof(const char *));
	++m_10;
	m_0c = off;
	new ((void *)((const char **)m_04[block] + off % 0x400)) const char *(*name);
}

// FUNCTION: STARFLEETOP 0x0045df4b
void c_0045dece::fn_0045df4b()
{
	if (m_10 != 0)
	{
		++m_0c;
		if ((unsigned int)(m_08 * 0x400) <= (unsigned int)m_0c)
			m_0c = 0;
		if (--m_10 == 0)
			m_0c = 0;
	}
}
