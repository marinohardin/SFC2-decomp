// Unit:      unsorted/fn_0051C000.cpp
// Functions: 0x0051c5d1 to 0x0051cfa8, 17 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <list>
#include <vector>

#include "unsorted/fn_0051cb7d_element.h"
#include "unsorted/tObject_0051c280_arg.h"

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

// HYPOTHESIS: the list's node allocator, as 0x00525bac; pointer-sized words stand in for the node
// type.
int* __stdcall fn_005d6b3c(int* a, int* b);

// HYPOTHESIS: the list is the one of the captains' requests (0x0051c2a0), by its 0x14-byte element.
// MATCH-ONLY: the library's single-element insert, the header's body written out as a
// specialization so that it has source lines in this unit and calls 0x005d6b3c by its name.
// FUNCTION: STARFLEETOP 0x0051cf6d
template<> std::list<tObject_0051c280_arg>::iterator std::list<tObject_0051c280_arg>::insert( iterator _P, const tObject_0051c280_arg& _X )
{
	_Nodeptr _S = _P._Mynode();
	_Acc::_Prev( _S ) = (_Nodeptr)fn_005d6b3c( (int*)_S, (int*)_Acc::_Prev( _S ) );
	_S = _Acc::_Prev( _S );
	_Acc::_Next( _Acc::_Prev( _S ) ) = _S;
	allocator.construct( &_Acc::_Value( _S ), _X );
	++_Size;
	return ( iterator( _S ) );
}

// MATCH-ONLY: never called; it makes VC6 emit the specialization above.
std::list<tObject_0051c280_arg>::iterator (std::list<tObject_0051c280_arg>::*g_fn_0051cf6d)( std::list<tObject_0051c280_arg>::iterator, const tObject_0051c280_arg& ) = &std::list<tObject_0051c280_arg>::insert;
