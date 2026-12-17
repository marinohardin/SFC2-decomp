// Unit:      unsorted/fn_0045092A.cpp
// Functions: 0x0045092a to 0x00450d17, 13 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <list>

// HYPOTHESIS: the class is unknown (no caller or symbol names it); it holds an int array at +0x138.
class fn_00450ae5_Object
{
public:
	int fn_00450ae5( int index );

	char	pad00[0x138];
	int		m_138[1];
};

// FUNCTION: STARFLEETOP 0x00450ae5
int fn_00450ae5_Object::fn_00450ae5( int index )
{
	return m_138[index];
}

// HYPOTHESIS: the element type is int; the list destructor 0x005d6a72 calls this range erase.
// FUNCTION: STARFLEETOP 0x00450bff
template<> std::list<int>::iterator std::list<int>::erase( iterator _F, iterator _L )
{
	while ( _F != _L )
		erase( _F++ );
	return ( _F );
}

template class std::list<int>;	// MATCH-ONLY: makes VC6 emit the range erase above out of line
