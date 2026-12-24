// Unit:      unsorted/fn_0051C000.cpp
// Functions: 0x0051c5d1 to 0x0051cfa8, 17 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <vector>

#include "unsorted/fn_0051cb7d_element.h"

// The library vector's range assign, the game's copy; it calls the vector's range erase (0x0051cf20)
// and range insert (0x0051cc8b).
// MATCH-ONLY: the library's body written as an inline specialization, so that it has a definition to
// claim and stays one of the copies any unit may emit.
// FUNCTION: STARFLEETOP 0x0051cb7d
template<> inline void std::vector<fn_0051cb7d_element, std::allocator<fn_0051cb7d_element> >::assign( const_iterator _F, const_iterator _L )
{
	erase( begin(), end() );
	insert( begin(), _F, _L );
}

// MATCH-ONLY: never called; it makes VC6 emit the specialization above, which nothing else in
// this unit calls.
void (std::vector<fn_0051cb7d_element>::*g_fn_0051cb7d)(const fn_0051cb7d_element*, const fn_0051cb7d_element*) = &std::vector<fn_0051cb7d_element>::assign;
