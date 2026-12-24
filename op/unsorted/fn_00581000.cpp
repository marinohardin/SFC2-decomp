// Unit:      unsorted/fn_00581000.cpp
// Functions: 0x005816bc to 0x00581a0f, 7 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <vector>

// HYPOTHESIS: the element type is not known; the placeholder takes this function's address.
class fn_0058195b_elem;

// MATCH-ONLY: the library's vector assign for a pointer vector, written out so that it has source
// lines in this unit.
// FUNCTION: STARFLEETOP 0x0058195b
template<> void std::vector<fn_0058195b_elem *>::assign( size_type _N, const value_type &_X ) { if ( size() < _N ) insert( end(), _N - size(), _X ); else if ( _N < size() ) erase( begin() + _N, end() ); }

// The variable that makes VC6 emit the function above is at the end of the file.


#include "unsorted/fn_0053f491_elem.h"

// HYPOTHESIS: 0x005400e7 is the element's assignment.
class fn_005400e7_owner
{
public:
	// MATCH-ONLY: forwards to the element's assignment, claimed as 0x005400e7.
	void fn_005400e7( const fn_005400e7_owner* other )
		{ *(fn_0053f491_elem*)this = *(const fn_0053f491_elem*)other; }
};

// The library's vector::erase( iterator ) for the element of 0x0053fe75.
// HYPOTHESIS: the element, by the stride of 0x74 and the assignment.
// MATCH-ONLY: written as a specialization so the body sits in this unit.
// FUNCTION: STARFLEETOP 0x005819ba
template<>
std::vector< fn_0053f491_elem >::iterator std::vector< fn_0053f491_elem >::erase( iterator _P )
{
	fn_0053f491_elem *last = _Last;
	fn_0053f491_elem *dest = _P;
	for ( fn_0053f491_elem *src = _P + 1; src != last; ++dest, ++src )
		((fn_005400e7_owner*)dest)->fn_005400e7( (const fn_005400e7_owner*)src );
	fn_0053f491_elem *e = _Last;
	for ( fn_0053f491_elem *p = e - 1; p != e; ++p )
		p->~fn_0053f491_elem();
	--_Last;
	return _P;
}

// MATCH-ONLY: never called; makes VC6 emit the specialization above.
void fn_005819ba_use( std::vector< fn_0053f491_elem >& v )
{
	v.erase( v.begin() );
}

// HYPOTHESIS: the element type is not known; a stand-in of 0x34 bytes with a virtual destructor.
class fn_00581a0f_elem
{
public:
	virtual ~fn_00581a0f_elem();
	bool operator<( const fn_00581a0f_elem & other ) const;
	bool operator==( const fn_00581a0f_elem & other ) const;

	char	pad04[0x34 - 0x4];
};

// The library's vector destructor for those elements.
// FUNCTION: STARFLEETOP 0x00581a0f
template<> std::vector<fn_00581a0f_elem>::~vector()
{
	_Destroy( _First, _Last );
	allocator.deallocate( _First, _End - _First );
	_First = 0, _Last = 0, _End = 0;
}

template class std::vector<fn_00581a0f_elem>;	// MATCH-ONLY: makes VC6 emit the destructor above out of line

// MATCH-ONLY: never read; taking the address makes VC6 emit 0x0058195b. It is down here because
// after this initializer VC6's listing names the wrong file for the functions that follow it.
void (std::vector<fn_0058195b_elem *>::*fn_0058195b_use)( std::vector<fn_0058195b_elem *>::size_type, fn_0058195b_elem * const & ) = &std::vector<fn_0058195b_elem *>::assign;
