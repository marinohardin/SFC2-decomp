// Placeholder written by tools/units.py. Delete this block when the unit's first
// function lands; the generator never touches a file with content.
// Unit:      unsorted/fn_004C7000.cpp
// Functions: 0x004c707c to 0x004c707c, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <new>

// HYPOTHESIS: an element of six words; the function copies one in place, as the library's _Construct.
class fn_004c707c_elem
{
public:
	int	m_00[6];
};

// FUNCTION: STARFLEETOP 0x004c707c
void fn_004c707c( fn_004c707c_elem *_P, const fn_004c707c_elem &_V )
{
	new ( (void *)_P ) fn_004c707c_elem( _V );
}
