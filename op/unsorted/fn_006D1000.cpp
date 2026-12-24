// Unit:      unsorted/fn_006D1000.cpp
// Functions: 0x006d1030 to 0x006d1fa0, 33 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/fn_006d2e00_tree.h"
#include "unsorted/fn_006dc5c0_tree.h"
#include "unsorted/fn_006d3ad0_Tree.h"
#include "unsorted/fn_006e3730_object.h"

// HYPOTHESIS: a library tree with the erase 0x006d2e00; its _Erase is 0x006d3ad0.
class fn_006d1700_tree : public fn_006d2e00_tree
{
public:
	void	fn_006d1700();

	// MATCH-ONLY: the library's _Erase, which the original expanded here.
	void	eraseNodes( _Nodeptr root )
	{
		for ( _Nodeptr next = root; next != _Nil; root = next )
		{
			((fn_006d3ad0_Tree *)this)->fn_006d3ad0( (fn_006d3ad0_Node *)_Right( next ) );
			next = _Left( next );
			((fn_006e3730_object *)&_Value( root ))->fn_006e3730( 0 );
			_Freenode( root );
		}
	}
	// MATCH-ONLY: the library's range erase, which ends in the begin() the original shares
	// between its trees (0x006dc5c0).
	fn_006dc5c0_tree::iterator	eraseRange( iterator first, iterator last )
	{
		if ( size() == 0 || first != begin() || last != end() )
		{
			while ( first != last )
				((fn_006d2e00_Tree *)this)->fn_006d2e00( first++ );
			return *(fn_006dc5c0_tree::iterator *)&first;
		}
		else
		{
			eraseNodes( _Root() );
			_Root() = _Nil, _Size = 0;
			_Lmost() = _Head, _Rmost() = _Head;
			return ( (fn_006dc5c0_tree *)this )->begin();
		}
	}
	// MATCH-ONLY: the library's ~_Tree.
	void	destroy()
	{
		eraseRange( begin(), end() );
		_Freenode( _Head );
		_Head = 0, _Size = 0;
		_Freenode( _Nil );
		_Nil = 0;
	}
};

// The tree's destructor.
// FUNCTION: STARFLEETOP 0x006d1700
void fn_006d1700_tree::fn_006d1700()
{
	destroy();
}
