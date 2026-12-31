// Unit:      unsorted/fn_00551857.cpp
// Functions: 0x00551857 to 0x005518c2, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tMissionCompleteResults.h"

// The element's copy into place is called out of line.
namespace std { template<> void _Construct( tObject_0053d20b* _P, const tObject_0053d20b& _V ); }

// MATCH-ONLY: the library's copy constructor of this vector, written out so that it has a
// definition to carry its address.
// FUNCTION: STARFLEETOP 0x00551857
template<>
std::vector< tObject_0053d20b >::vector( const std::vector< tObject_0053d20b >& _X )
	: allocator( _X.allocator )
{
	_First = allocator.allocate( _X.size(), (void*)0 );
	_Last = _Ucopy( _X.begin(), _X.end(), _First );
	_End = _Last;
}

// MATCH-ONLY: never called; makes VC6 emit the specialization above out of line.
#pragma inline_depth(0)
void fn_00551857_use( const std::vector< tObject_0053d20b >& v )
{
	new std::vector< tObject_0053d20b >( v );
}
#pragma inline_depth()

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

#include <stdlib.h>

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose empty destructor is folded to 0x004bd431; nothing names it.
// FUNCTION: STARFLEETOP 0x0055192c
void fn_0055192c() { atexit( fn_004bd431 ); }
