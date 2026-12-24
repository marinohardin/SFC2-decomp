// Unit:      unsorted/fn_00573220.cpp
// Functions: 0x00573220 to 0x0057362c, 7 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tNewsStory.h"
#include <vector>

// MATCH-ONLY: defined in unsorted/fn_00460000.cpp (0x0046090a); declared so that this unit does not
// emit the library's own copy, which differs.
template<> std::vector<std::string>& std::vector<std::string>::operator=( const std::vector<std::string>& _X );

// The library's vector destructor for news stories (0x80-byte elements destroyed through their
// virtual destructor); the news procedures fill such vectors.
// FUNCTION: STARFLEETOP 0x005735f4
template<> std::vector< tNewsStory >::~vector()
{
	_Destroy( _First, _Last );
	allocator.deallocate( _First, _End - _First );
	_First = 0, _Last = 0, _End = 0;
}

// MATCH-ONLY: never called; the callers of the instantiation above live in other units, and
// this makes VC6 emit it out of line here.
void fn_005735f4_use( std::vector< tNewsStory >* stories )
{
	stories->~vector();
}

// HYPOTHESIS: the library's single erase for this element, as for 0x0053f546.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x0057362c
template<>
std::vector< tNewsStory >::iterator std::vector< tNewsStory >::erase( iterator _P )
{
	tNewsStory *last = _Last;
	tNewsStory *dest = _P;
	for ( tNewsStory *src = _P + 1; src != last; ++dest, ++src )
		*dest = *src;
	tNewsStory *e = _Last;
	for ( tNewsStory *p = e - 1; p != e; ++p )
		p->~tNewsStory();
	--_Last;
	return _P;
}

// MATCH-ONLY: never called; makes VC6 emit the specialization above.
void fn_0057362c_use( std::vector< tNewsStory >& v )
{
	tNewsStory* (std::vector< tNewsStory >::*single_erase)( tNewsStory* ) = &std::vector< tNewsStory >::erase;
	(v.*single_erase)( v.begin() );
}
