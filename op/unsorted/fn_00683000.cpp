// Unit:      unsorted/fn_00683000.cpp
// Functions: 0x00683120 to 0x00683ef0, 11 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/fn_006353f0_tree.h"
#include "unsorted/fn_00684500_Tree.h"

// HYPOTHESIS: a library tree with the erase and _Inc of the map of request queues; its _Erase is
// 0x00684500, and its value's deleting destructor the one that map's values fold with.
class fn_00683e20_tree : public fn_00684120_tree
{
public:
	void	fn_00683e20();

	// MATCH-ONLY: the library's _Erase, which the original expanded here.
	void	eraseNodes( _Nodeptr root )
	{
		for ( _Nodeptr next = root; next != _Nil; root = next )
		{
			((fn_00684500_Tree *)this)->fn_00684500( (fn_00684500_Node *)_Right( next ) );
			next = _Left( next );
			std::_Destroy( &_Value( root ) );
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
				erase( first++ );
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
// FUNCTION: STARFLEETOP 0x00683e20
void fn_00683e20_tree::fn_00683e20()
{
	destroy();
}
