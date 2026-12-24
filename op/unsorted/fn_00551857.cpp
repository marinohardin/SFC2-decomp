// Unit:      unsorted/fn_00551857.cpp
// Functions: 0x00551857 to 0x005518c2, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tMissionCompleteResults.h"

// FUNCTION: STARFLEETOP 0x005518c2
template<>
std::vector< tObject_0053d20b >::iterator std::vector< tObject_0053d20b >::erase( iterator _P )
{
	tObject_0053d20b *last = _Last;
	tObject_0053d20b *dest = _P;
	for ( tObject_0053d20b *src = _P + 1; src != last; ++dest, ++src )
		*dest = *src;
	tObject_0053d20b *e = _Last;
	for ( tObject_0053d20b *p = e - 1; p != e; ++p )
		p->~tObject_0053d20b();
	--_Last;
	return _P;
}

// MATCH-ONLY: a user so that the specialization above is emitted out of line.
void fn_005518c2_user( std::vector< tObject_0053d20b > *v )
{
	v->erase( v->begin() );
}
