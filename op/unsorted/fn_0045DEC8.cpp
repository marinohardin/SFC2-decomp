// Unit:      unsorted/fn_0045DEC8.cpp
// Functions: 0x0045dec8 to 0x0045df74, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <algorithm>
#include <new>

#include "unsorted/tState_Campaign.h"
#include "unsorted/fn_0045e01d_object.h"
#include "unsorted/fn_005d97a8_object.h"

// Defined in unsorted/fn_0045E000.cpp (0x0045e34c, 0x0045e38f).
namespace std
{
template<> c_0045dece_iterator copy_backward( c_0045dece_iterator _F, c_0045dece_iterator _L, c_0045dece_iterator _X );
template<> c_0045dece_iterator copy( c_0045dece_iterator _F, c_0045dece_iterator _L, c_0045dece_iterator _X );
}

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

// The library deque's erase of a range: the shorter side is moved over the gap.
// FUNCTION: STARFLEETOP 0x0045df74
c_0045dece_iterator c_0045dece::fn_0045df74(c_0045dece_iterator first, c_0045dece_iterator last)
{
	unsigned int count = last - first;
	unsigned int before = first - mBegin();
	if (before < (unsigned int)(mEnd() - last))
	{
		std::copy_backward(mBegin(), first, last);
		for (; 0 < count; --count)
			fn_0045df4b();
	}
	else
	{
		std::copy(last, mEnd(), first);
		// MATCH-ONLY: the cast names the pop at the back by the class its other callers use.
		for (; 0 < count; --count)
			reinterpret_cast<fn_005d97a8_object *>(this)->fn_005f7aeb();
	}
	return before == 0 ? mBegin() : mBegin() + before;
}
