// Unit:      unsorted/fn_005D8000.cpp
// Functions: 0x005d8845 to 0x005d8ff5, 22 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_005d8e6f_owner
{
public:
	int fn_005d8e6f();

	int	m_0;
};

// FUNCTION: STARFLEETOP 0x005d8e6f
int fn_005d8e6f_owner::fn_005d8e6f()
{
	return m_0;
}

#include "Common/Thread/Thread.h"

// MATCH-ONLY: serves 0x005d8ec8, the tInterlockedScalar<bool> deleting destructor; the
// explicit specialization gives the claim a destructor definition in this unit. It is inline, as
// the template's own is, so that every unit's copy is of one kind.
// FUNCTION: STARFLEETOP 0x005d8ec8
template<>
inline tInterlockedScalar< bool >::~tInterlockedScalar()
{
}

// MATCH-ONLY: the explicit instantiation makes this unit emit it.
template class tInterlockedScalar< bool >;
