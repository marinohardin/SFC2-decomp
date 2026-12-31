// Unit:      unsorted/fn_00486000.cpp
// Functions: 0x0048605e to 0x004860c8, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <map>

#include "unsorted/fn_00486000_value.h"

// HYPOTHESIS: the map is std::map<nDatabase::tID, fn_00486000_value>.
typedef std::map<nDatabase::tID, fn_00486000_value>::_Imp fn_0048605e_tree;

// MATCH-ONLY: written as specializations so the copies' bodies sit in this unit.
// FUNCTION: STARFLEETOP 0x0048605e
template<> void fn_0048605e_tree::_Erase( _Nodeptr _X )
{
	for ( _Nodeptr _Y = _X; _Y != _Nil; _X = _Y )
	{
		_Erase( _Right( _Y ) );
		_Y = _Left( _Y );
		_Destval( &_Value( _X ) );
		_Freenode( _X );
	}
}

// FUNCTION: STARFLEETOP 0x00486096
template<> void fn_0048605e_tree::iterator::_Inc()
{
	if ( !_Isnil( _Right( _Ptr ) ) )
		_Ptr = _Min( _Right( _Ptr ) );
	else
	{
		_Nodeptr _P;
		while ( _Ptr == _Right( _P = _Parent( _Ptr ) ) )
			_Ptr = _P;
		if ( _Right( _Ptr ) != _P )
			_Ptr = _P;
	}
}

// The destructor of the map's value, a tID and a fn_00486000_value; the compiler generates it.
// FUNCTION: STARFLEETOP 0x004860c8 ??1?$pair@$$CBVtID@nDatabase@@Vfn_00486000_value@@@std@@QAE@XZ

// MATCH-ONLY: instantiating the tree keeps an out-of-line copy of the members above.
template class std::_Tree<nDatabase::tID, std::pair<const nDatabase::tID, fn_00486000_value>, std::map<nDatabase::tID, fn_00486000_value>::_Kfn, std::less<nDatabase::tID>, std::allocator<fn_00486000_value> >;

#include "Tiger/tvectormath.h"

// HYPOTHESIS: a global matrix at 0x009157e8; its name is not known.
// FUNCTION: STARFLEETOP 0x0048611a
tMatrix g_009157e8;
