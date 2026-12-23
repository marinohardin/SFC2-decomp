// Unit:      unsorted/fn_0045092A.cpp
// Functions: 0x0045092a to 0x00450d17, 13 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <list>
#include <set>

#include "unsorted/fn_004832b3_elem.h"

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

typedef std::_Tree<fn_004832b3_elem, fn_004832b3_elem, std::set<fn_004832b3_elem>::_Kfn, std::less<fn_004832b3_elem>, std::allocator<fn_004832b3_elem> > fn_00450b29_Tree;

// The set's range erase, which the destructor 0x004832b3 calls.
// MATCH-ONLY: written as a specialization so that the body sits in this unit.
// FUNCTION: STARFLEETOP 0x00450b29
template<> fn_00450b29_Tree::iterator fn_00450b29_Tree::erase( iterator _F, iterator _L )
{
	if ( size() == 0 || _F != begin() || _L != end() )
	{
		while ( _F != _L )
			erase( _F++ );
		return ( _F );
	}
	else
	{
		_Erase( _Root() );
		_Root() = _Nil, _Size = 0;
		_Lmost() = _Head, _Rmost() = _Head;
		return ( begin() );
	}
}

template class std::set<fn_004832b3_elem>;	// MATCH-ONLY: makes VC6 emit the range erase above out of line

// HYPOTHESIS: the element type is int; the list destructor 0x005d6a72 calls this range erase.
// FUNCTION: STARFLEETOP 0x00450bff
template<> std::list<int>::iterator std::list<int>::erase( iterator _F, iterator _L )
{
	while ( _F != _L )
		erase( _F++ );
	return ( _F );
}

template class std::list<int>;	// MATCH-ONLY: makes VC6 emit the range erase above out of line
