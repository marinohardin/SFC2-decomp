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

// MATCH-ONLY: never read; taking the address makes VC6 emit the function above.
void (std::vector<fn_0058195b_elem *>::*fn_0058195b_use)( std::vector<fn_0058195b_elem *>::size_type, fn_0058195b_elem * const & ) = &std::vector<fn_0058195b_elem *>::assign;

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
